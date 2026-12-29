// Game Vault fork: see gv_entry.h.
#include "gv_entry.h"

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>

#include "host_log.h"

namespace {
struct Gopher64BaseApi {
    uint32_t size, version;
    void (*log)(const wchar_t* line);
    const char* (*av_version_info)();
    const wchar_t* local_folder;
    uint8_t* top_base;
    uint64_t top_size;
    const wchar_t* top_version;
    const wchar_t* top_from;
    void (*mark_good)();
    void (*set_crash_filter)(long (*filter)(void* exception_pointers));
};
const Gopher64BaseApi* g_api = nullptr;
std::wstring g_state_path;
}  // namespace

void gv_run_state(const char* state) {
    if (g_state_path.empty()) return;
    // Windows still sends Suspending while a crashed app is being closed: "crashed" stands.
    static volatile LONG crashed = 0;
    if (crashed) return;
    if (!std::strcmp(state, "crashed")) InterlockedExchange(&crashed, 1);
    const HANDLE file = CreateFile2(g_state_path.c_str(), GENERIC_WRITE, 0, CREATE_ALWAYS, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(file, state, static_cast<DWORD>(std::strlen(state)), &written, nullptr);
    FlushFileBuffers(file);
    CloseHandle(file);
}

std::string gv_module_version() {
    std::string text;
    if (g_api && g_api->version >= 2 && g_api->top_version)
        for (const wchar_t* c = g_api->top_version; *c; c++) text.push_back(static_cast<char>(*c));
    return text;
}

extern "C" __declspec(dllexport) int Gopher64TopMain(const Gopher64BaseApi* api) {
    g_api = api;
    if (api->version >= 2) {
        if (api->local_folder) g_state_path = std::wstring(api->local_folder) + L"\\run_state.txt";
        gv_run_state("running");
        host_log_on_crash([] { gv_run_state("crashed"); });
        host_log_set_module(api->top_base, api->top_size, api->set_crash_filter);
        using Windows::ApplicationModel::Core::CoreApplication;
        CoreApplication::Suspending += ref new Windows::Foundation::EventHandler<Windows::ApplicationModel::SuspendingEventArgs^>(
            [](Platform::Object^, Windows::ApplicationModel::SuspendingEventArgs^) { gv_run_state("suspended"); });
        CoreApplication::Resuming += ref new Windows::Foundation::EventHandler<Platform::Object^>(
            [](Platform::Object^, Platform::Object^) { gv_run_state("running"); });
        if (api->mark_good) {
            std::thread([] {
                std::this_thread::sleep_for(std::chrono::seconds(45));
                g_api->mark_good();
            }).detach();
        }
    }
    return gv_start();
}
