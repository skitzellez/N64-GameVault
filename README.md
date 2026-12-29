# Gopher64 for Game Vault

Nintendo 64 on Xbox Series X|S (Dev Mode), started straight from [Game Vault](https://gamevault.fyi).

This is a small fork of **[Gopher64 UWP by Marcelo Frau](https://github.com/marcelofrau/gopher64)**, which brings **[gopher64](https://github.com/gopher64/gopher64)** to the Xbox. The emulator, the Xbox port, the recompiler, the menus and the artwork are their work. Please support them.

If you want Gopher64 on its own, without Game Vault, use Marcelo's app: it is the original, and both can be installed side by side.

## What This Fork Adds

- Starts games from Game Vault and goes back to it when you leave
- Keeps saves and save states in your Game Vault folder, named after the game
- Brings your progress along from RetroArch (Mupen64Plus-Next) the first time you play a game
- FPS text is off until you turn it on
- The developer test server is off

## How To Play

1. In Game Vault, open a Nintendo 64 game and go to **Game Settings > Emulator**
2. Choose **Gopher64 for Game Vault (Accurate)**
3. Press **View** in the game for save states, cheats, picture settings and **Return to Game Vault**

You need your own games. None are included.

## Credits

- **gopher64**: loganmc10 and the gopher64 contributors
- **Gopher64 UWP** (Xbox port, recompiler, console menus, artwork): Marcelo Frau
- **paraLLEl-RDP and Granite**: Themaister (Hans-Kristian Arntzen)
- **Mesa and Dozen**: the Mesa project, with Xbox work by SternXD and Marcelo Frau
- **SDL3**: the SDL project, with the Xbox version by SternXD
- **Dear ImGui**: Omar Cornut
- **rcheevos**: RetroAchievements
- Parts adapted in gopher64 from **mupen64plus** and **ares**

All licenses: [THIRD_PARTY_LICENSES.md](docs/xbox-port/THIRD_PARTY_LICENSES.md)

## Building

See [README.upstream.md](README.upstream.md) and `docs/xbox-port`. Set `GOPHER64_SDL3_PINNED=1` to always build the pinned SDL3.

## License

GPL-3.0, like gopher64. See [LICENSE](LICENSE).
