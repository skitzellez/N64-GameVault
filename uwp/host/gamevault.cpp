// Game Vault fork. See gamevault.h.
#include "gamevault.h"

#include <windows.h>
#include <fileapifromapp.h>

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>

#include "host_log.h"

namespace {
constexpr wchar_t kLinkVariable[] = L"G64_LINK_URI";
constexpr wchar_t kImportVariable[] = L"G64_IMPORT_SRM";
constexpr wchar_t kLogName[] = L"N64 (Gopher64) - last session.txt";
constexpr int64_t kSecond = 10000000;          // FILETIME units
constexpr int64_t kSameTime = 3 * kSecond;     // FAT drives keep times in steps of two seconds
constexpr wchar_t kStemVariable[] = L"G64_SAVE_STEM";
const wchar_t* const kFolders[] = {L"saves", L"states"};

std::atomic<bool> active{false};
std::mutex wake_mutex;
std::condition_variable wake;
bool stopping = false;
std::thread mirror;
std::wstring local_root, home_folder, current_game, current_stem;

struct FileState {
    int64_t time = 0, size = 0;
    bool changed = false;  // the archive attribute: Windows sets it on every write, push() clears it
};

std::string narrow(const std::wstring& text) {
    if (text.empty()) return {};
    std::string out(WideCharToMultiByte(CP_UTF8, 0, text.data(), int(text.size()), nullptr, 0, nullptr, nullptr), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), int(text.size()), out.data(), int(out.size()), nullptr, nullptr);
    return out;
}
void log(const std::string& text) { host_log("gamevault", text); }

int64_t join(DWORD high, DWORD low) { return (int64_t(high) << 32) | low; }

bool file_state(const std::wstring& path, FileState& state) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExFromAppW(path.c_str(), GetFileExInfoStandard, &data) ||
        (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        return false;
    state.time = join(data.ftLastWriteTime.dwHighDateTime, data.ftLastWriteTime.dwLowDateTime);
    state.size = join(data.nFileSizeHigh, data.nFileSizeLow);
    state.changed = (data.dwFileAttributes & FILE_ATTRIBUTE_ARCHIVE) != 0;
    return true;
}

DWORD folder_attributes(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    return GetFileAttributesExFromAppW(path.c_str(), GetFileExInfoStandard, &data) ? data.dwFileAttributes : INVALID_FILE_ATTRIBUTES;
}

// This game's files: "<game file name>.<something>", as RetroArch and Game Vault's Saves page name them.
std::vector<std::wstring> game_files(const std::wstring& folder) {
    std::vector<std::wstring> files;
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileExFromAppW((folder + L"\\*").c_str(), FindExInfoBasic, &data, FindExSearchNameMatch, nullptr, 0);
    if (find == INVALID_HANDLE_VALUE) return files;
    const std::wstring start = current_stem + L".";
    do {
        const std::wstring name = data.cFileName;
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || _wcsnicmp(name.c_str(), start.c_str(), start.size()) ||
            name.find(L'.', start.size()) != std::wstring::npos)  // "Game.v2.eep" is another game, "x.gvtmp" half a copy
            continue;
        files.push_back(name);
    } while (FindNextFileW(find, &data));
    FindClose(find);
    return files;
}

std::wstring local_folder(const wchar_t* kind) { return local_root + L"\\data\\" + kind; }
std::wstring drive_folder(const wchar_t* kind) { return home_folder + L"\\" + kind + L"\\Gopher64"; }

// The levels above the drive's own folders answer "access denied" when they exist, so only the result counts.
void make_folders(const std::wstring& path) {
    for (size_t at = path.find(L'\\', 3); at != std::wstring::npos; at = path.find(L'\\', at + 1))
        CreateDirectoryFromAppW(path.substr(0, at).c_str(), nullptr);
    CreateDirectoryFromAppW(path.c_str(), nullptr);
}

// Through a temporary name, so pulling the drive out mid-copy cannot damage the previous save.
bool copy_file(const std::wstring& from, const std::wstring& to) {
    const std::wstring temporary = to + L".gvtmp";
    if (!CopyFileFromAppW(from.c_str(), temporary.c_str(), FALSE)) return false;
    if (ReplaceFileFromAppW(to.c_str(), temporary.c_str(), nullptr, 0, nullptr, nullptr) ||
        MoveFileFromAppW(temporary.c_str(), to.c_str()))
        return true;
    const DWORD error = GetLastError();
    // Some drives refuse the replace: fall back to a plain copy.
    if (CopyFileFromAppW(from.c_str(), to.c_str(), FALSE)) {
        DeleteFileFromAppW(temporary.c_str());
        return true;
    }
    DeleteFileFromAppW(temporary.c_str());
    SetLastError(error);
    return false;
}

// Before the game: the drive's files count, unless the console has progress that never reached the drive.
void pull() {
    int count = 0;
    CreateDirectoryW((local_root + L"\\data").c_str(), nullptr);
    for (const wchar_t* kind : kFolders) {
        const std::wstring from = drive_folder(kind), to = local_folder(kind);
        make_folders(from);
        CreateDirectoryW(to.c_str(), nullptr);
        const DWORD attributes = folder_attributes(from);
        if (attributes == INVALID_FILE_ATTRIBUTES) {
            log("the drive's folder cannot be opened: " + narrow(from) + " (Windows error " + std::to_string(GetLastError()) + ")");
            continue;
        }
        for (const std::wstring& name : game_files(to)) {
            FileState here, there;
            const std::wstring path = to + L"\\" + name;
            // It was on the drive and is gone there: deleted in Game Vault, or another drive.
            if (file_state(path, here) && !here.changed && !file_state(from + L"\\" + name, there)) DeleteFileW(path.c_str());
        }
        for (const std::wstring& name : game_files(from)) {
            FileState here, there;
            const std::wstring path = to + L"\\" + name;
            if (!file_state(from + L"\\" + name, there)) continue;
            if (file_state(path, here) && (here.changed ? here.time + kSameTime >= there.time
                                                        : here.time == there.time && here.size == there.size))
                continue;
            if (copy_file(from + L"\\" + name, path)) {
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
                ++count;
            } else {
                log("could not read " + narrow(from + L"\\" + name) + " (Windows error " + std::to_string(GetLastError()) + ")");
            }
        }
    }
    log("saves: " + std::to_string(count) + " file(s) taken from the drive");
}

void push(bool final) {
    static bool reported = false;
    for (const wchar_t* kind : kFolders) {
        for (const std::wstring& name : game_files(local_folder(kind))) {
            const std::wstring path = local_folder(kind) + L"\\" + name, target = drive_folder(kind) + L"\\" + name;
            FileState before, after;
            if (!file_state(path, before) || !before.changed) continue;
            FILETIME now{};
            GetSystemTimeAsFileTime(&now);
            if (!final && join(now.dwHighDateTime, now.dwLowDateTime) - before.time < kSecond) continue;  // still being written
            SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);  // first: a write during the copy marks it again
            if (copy_file(path, target) && file_state(path, after) && after.time == before.time && after.size == before.size) {
                log("saved to the drive: " + narrow(name));
                continue;
            }
            const DWORD error = GetLastError();
            SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_ARCHIVE);  // tried again next time
            if (!reported || final) log("not on the drive yet: " + narrow(target) + " (Windows error " + std::to_string(error) + ")");
            reported = true;
        }
    }
}

void copy_log() {
    CopyFileFromAppW((local_root + L"\\gopher64-host.log").c_str(), (home_folder + L"\\logs\\" + kLogName).c_str(), FALSE);
}

// The first time a game runs here, its progress from RetroArch (Mupen64Plus-Next) comes along. The core splits the
// file only when the game has no save of its own yet (src/ui/uwp/import.rs).
void find_retroarch_save(const GameVaultLink& link) {
    SetEnvironmentVariableW(kImportVariable, nullptr);
    const std::wstring to = local_root + L"\\retroarch-import.srm";
    DeleteFileW(to.c_str());
    if (CopyFileFromAppW((link.home + L"\\saves\\Mupen64Plus-Next\\" + current_stem + L".srm").c_str(), to.c_str(), FALSE)) {
        SetEnvironmentVariableW(kImportVariable, to.c_str());
        log("RetroArch save found for this game");
    }
}

std::wstring link_uri() {
    std::wstring text(GetEnvironmentVariableW(kLinkVariable, nullptr, 0), L'\0');
    if (text.empty()) return text;
    text.resize(GetEnvironmentVariableW(kLinkVariable, text.data(), DWORD(text.size())));
    return text;
}

bool parse(const std::wstring& text, GameVaultLink& link) {
    try {
        auto query = (ref new Windows::Foundation::Uri(ref new Platform::String(text.c_str())))->QueryParsed;
        for (unsigned i = 0; i < query->Size; ++i) {
            auto entry = query->GetAt(i);
            const std::wstring name(entry->Name->Data()), value(entry->Value->Data());
            if (name == L"cmd") link.game = value;
            if (name == L"home") link.home = value;
        }
    } catch (Platform::Exception^ error) {
        log("bad link: " + narrow(error->Message->Data()));
    }
    while (!link.home.empty() && link.home.back() == L'\\') link.home.pop_back();
    return !link.game.empty();
}
} // namespace

bool gv_take_link(GameVaultLink& link) {
    const std::wstring text = link_uri();
    if (text.empty()) return false;
    SetEnvironmentVariableW(kLinkVariable, nullptr);
    link = {};
    if (!parse(text, link)) return false;
    log("link: game=" + narrow(link.game) + " home=" + narrow(link.home));
    return true;
}

bool gv_has_link() { return GetEnvironmentVariableW(kLinkVariable, nullptr, 0) != 0; }
bool gv_active() { return active; }
extern "C" bool g64_gv_active() { return active; }

extern "C" bool g64_gv_link_waiting() {
    if (!gv_has_link()) return false;
    GameVaultLink link;
    if (parse(link_uri(), link) && (!active || _wcsicmp(link.game.c_str(), current_game.c_str()))) return true;
    // The same game again: carry on where it is.
    SetEnvironmentVariableW(kLinkVariable, nullptr);
    return false;
}

std::wstring gv_game_name(const GameVaultLink& link) {
    std::wstring name = link.game.substr(link.game.find_last_of(L"\\/") + 1);  // npos + 1 = 0: no folder
    if (const size_t dot = name.rfind(L'.'); dot != std::wstring::npos) name.resize(dot);
    // Game Vault's copy of a network game: "<name> [net 1a2b3c4d]". The saves belong to the game itself.
    if (const size_t net = name.rfind(L" [net "); net != std::wstring::npos && name.back() == L']') name.resize(net);
    return name;
}

void gv_session_begin(const std::wstring& local_state, const GameVaultLink& link) {
    gv_session_end();
    active = true;
    current_game = link.game;
    local_root = local_state;
    home_folder = link.home;
    current_stem = gv_game_name(link);
    SetEnvironmentVariableW(kStemVariable, current_stem.c_str());
    if (home_folder.empty()) {
        SetEnvironmentVariableW(kImportVariable, nullptr);
        log("no Game Vault folder: saves stay on the console");
        return;
    }
    make_folders(home_folder + L"\\logs");
    pull();
    find_retroarch_save(link);
    stopping = false;
    mirror = std::thread([] {
        std::unique_lock<std::mutex> lock(wake_mutex);
        for (int round = 1; !wake.wait_for(lock, std::chrono::seconds(2), [] { return stopping; }); ++round) {
            lock.unlock();
            push(false);
            if (round % 8 == 1) copy_log();
            lock.lock();
        }
    });
}

void gv_session_end() {
    if (mirror.joinable()) {
        {
            std::lock_guard<std::mutex> lock(wake_mutex);
            stopping = true;
        }
        wake.notify_all();
        mirror.join();
        push(true);
        log("session closed");
        copy_log();
    }
    SetEnvironmentVariableW(kStemVariable, nullptr);
    active = false;
    current_game.clear();
}
