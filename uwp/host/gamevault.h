// Game Vault fork: start a game from a link, keep saves on the games drive, go back afterwards.
//   gamevault-n64:?cmd=<game path>&home=<Game Vault folder>&launchOnExit=<link to open when done>
// SDL (scripts/uwp/SDL3-pointer-access.patch) leaves each link in G64_LINK_URI and opens launchOnExit after main().
#pragma once

#include <string>

struct GameVaultLink {
    std::wstring game, home;
};

bool gv_take_link(GameVaultLink& link);  // true once per link that names a game
bool gv_has_link();                      // one is waiting (cheap)
bool gv_active();                        // the running game was started by Game Vault

// The game's own name: file name without folder, extension and the " [net ...]" of a network copy.
std::wstring gv_game_name(const GameVaultLink& link);

// Copies the game's files from <home>\saves\Gopher64 and states\Gopher64 into LocalState\data and keeps the drive
// up to date while the game runs. Works on LocalState so a slow or unplugged drive never stalls the game.
void gv_session_begin(const std::wstring& local_state, const GameVaultLink& link);
void gv_session_end();

extern "C" {
bool g64_gv_active();
bool g64_gv_link_waiting();  // another game was chosen in Game Vault while one is running
}
