// Game Vault fork: a launcher in the package may start this app from a module (Gopher64TopMain in gv_entry.cpp).
#pragma once

#include <string>

// How this run stands (LocalState/run_state.txt): running, suspended, closed or crashed. Does nothing without a launcher.
void gv_run_state(const char* state);

// This module's version ("1.2.6.1010") and where it came from, as the launcher told; empty without one.
std::string gv_module_version();

// Starts the app (main.cpp).
int gv_start();
