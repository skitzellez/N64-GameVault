<p align="center">
  <img src="https://raw.githubusercontent.com/skitzellez/xbox-game-vault/main/GameVault/art/logo-banner.png" alt="Game Vault" width="720">
</p>

<h3 align="center">Gopher64 for Game Vault</h3>

<p align="center">
  <b>Nintendo 64 games on your Xbox, true to the original console.</b><br>
  A small fork of <a href="https://github.com/marcelofrau/gopher64">Gopher64 UWP by Marcelo Frau</a>, made to start from <a href="https://github.com/skitzellez/xbox-game-vault">Game Vault</a> on <b>Xbox Series X|S</b> in Dev Mode:
  pick a Nintendo 64 game in Game Vault and it plays here, then you are back in Game Vault.
</p>

<!-- gv-buttons:start -->
<p align="center">
  <a href="https://github.com/skitzellez/N64-GameVault/releases/latest"><img alt="DOWNLOAD N64" src="https://img.shields.io/badge/DOWNLOAD-N64-107C10?style=for-the-badge&logo=xbox&logoColor=white"></a>
  &nbsp;
  <a href="https://github.com/skitzellez/xbox-game-vault"><img alt="Get Game Vault" src="https://img.shields.io/badge/GET-Game%20Vault-107C10?style=for-the-badge&logo=xbox&logoColor=white"></a>
  &nbsp;
  <a href="https://discord.gg/RmhhWgguvw"><img alt="Join the Game Vault Discord" src="https://img.shields.io/badge/JOIN-Discord-5865F2?style=for-the-badge&logo=discord&logoColor=white"></a>
  &nbsp;
  <a href="https://www.patreon.com/Skitzelles"><img alt="Support on Patreon" src="https://img.shields.io/badge/SUPPORT-Patreon-F96854?style=for-the-badge&logo=patreon&logoColor=white"></a>
</p>
<!-- gv-buttons:end -->

<p align="center">
  <img src="docs/assets/screenshots/pause-menu.png" alt="The menu over a running game" width="720">
</p>

## 🎮 What it is

[Gopher64](https://github.com/gopher64/gopher64) is a Nintendo 64 emulator by loganmc10 (Logan McNaughton) that aims to work like the real console.
[Marcelo Frau](https://github.com/marcelofrau) brought it to the Xbox: the port, the speed work, the controller menus and the artwork are his.
This fork only adds what Game Vault needs.

If you want it on its own, without Game Vault, use [Marcelo's app](https://github.com/marcelofrau/gopher64/releases). It is the original, and both can be installed side by side.

**No games are included.** Bring your own, and only play what you have the right to play.

## ✨ What this fork adds

| | |
|---|---|
| 🎯 **Starts from Game Vault** | Pick a Nintendo 64 game in Game Vault and it starts here. Leave it and you are back in Game Vault. |
| 💾 **Saves on your drive** | Saves and save states go in your `Game Vault` folder, named after the game, so they survive a reinstall. |
| 🔁 **Your progress comes along** | The first time you play a game here, its save from RetroArch (Mupen64Plus-Next) is copied over. |
| 🌐 **Network games** | Games on your PC or NAS work too, through Game Vault. |

## 1️⃣ 2️⃣ 3️⃣ How to play

| | |
|---|---|
| **1** | Install [Game Vault](https://github.com/skitzellez/xbox-game-vault). Its setup adds this app, or press **RT** in Game Vault to add it. |
| **2** | Open a Nintendo 64 game's **Game Settings**, go to **Emulator** and choose **Gopher64 for Game Vault (Accurate)**. |
| **3** | Press **A** on the game to play. |

Automatic keeps using RetroArch, so nothing changes until you choose this one.

## 🕹️ Controls

| Controller | What it does |
|---|---|
| View | The menu: save states, cheats, picture settings and **Return to Game Vault** |

## 📜 Credits and licence

- **[gopher64](https://github.com/gopher64/gopher64)**: Logan McNaughton (loganmc10) and the gopher64 contributors.
- **[Gopher64 UWP](https://github.com/marcelofrau/gopher64)**: Marcelo Frau. The Xbox port, the recompiler, the controller menus and the artwork.
- **[paraLLEl-RDP and Granite](https://github.com/Themaister/parallel-rdp-standalone)**: Themaister (Hans-Kristian Arntzen).
- **[Mesa and Dozen](https://gitlab.freedesktop.org/mesa/mesa)**: the Mesa project and Microsoft, with Xbox work by [SternXD](https://github.com/SternXD/mesa-uwp) and [Marcelo Frau](https://github.com/marcelofrau/mesa-uwp).
- **[SDL3](https://github.com/libsdl-org/SDL)** and SDL_ttf: the SDL project, with the Xbox version by [SternXD](https://github.com/SternXD/SDL3-uwp).
- **[Dear ImGui](https://github.com/ocornut/imgui)**: Omar Cornut.
- **[rcheevos](https://github.com/RetroAchievements/rcheevos)**: RetroAchievements.
- Parts adapted in gopher64 from **[mupen64plus](https://github.com/mupen64plus/mupen64plus-core)** and **[ares](https://github.com/ares-emulator/ares)**.
- **[Tela icons](https://github.com/vinceliuice/Tela-icon-theme)**: vinceliuice. Fonts: **[Exo 2](https://github.com/googlefonts/Exo-2.0)** (Open Font License) and **[ChiKareGo2](https://www.pentacom.jp/pentacom/bitfontmaker2/gallery/?id=3780)** by Giles Booth (Creative Commons Attribution).
- Game Vault changes: [Skitzelles](https://github.com/skitzellez).

All licences: [THIRD_PARTY_LICENSES.md](docs/xbox-port/THIRD_PARTY_LICENSES.md). This app is GPL-3.0, like gopher64: see [LICENSE](LICENSE).
Building it: see [README.upstream.md](README.upstream.md), which is Marcelo's own page, and set `GOPHER64_SDL3_PINNED=1`.

This is a modified version, not made or supported by gopher64 or Marcelo Frau. Please report problems with this app to Game Vault, not to them.
Nintendo 64 is a trademark of Nintendo, which has nothing to do with this project.

<!-- gv-family:start -->
## 🎮 The Game Vault family

Game Vault is one launcher plus emulators built to work with it. **Install [Game Vault](https://github.com/skitzellez/xbox-game-vault) and its setup adds the emulators for you**; for anything it leaves out, press **RT** in Game Vault.

**Apps**

| Project | What it is | Runs on |
|---|---|---|
| [Game Vault](https://github.com/skitzellez/xbox-game-vault) | The launcher: plug in a USB drive, pick a game, play. | Xbox Series X&#124;S |
| [Game Vault for Android](https://github.com/skitzellez/game-vault-android) | The same game library for phones, tablets and Android TV (beta). | Android |
| Game Vault for iPhone | The Game Vault look on iPhone (early test, not out yet). | iPhone |

**Emulators built for Game Vault**

| Project | What it is | Runs on |
|---|---|---|
| [Game Vault · Xbox (xbased)](https://github.com/skitzellez/xbased-GameVault) | Original Xbox and Sega Chihiro arcade | Xbox Series X&#124;S |
| [xemu for Xbox Dev Mode](https://github.com/skitzellez/xemu-uwp) | Original Xbox (the backup for games that need it) | Xbox Series X&#124;S |
| [Xenia for Game Vault](https://github.com/skitzellez/Xenia-GameVault) | Xbox 360 | Xbox Series X&#124;S |
| [DuckStation for Game Vault](https://github.com/skitzellez/PS1-GameVault) | PlayStation | Xbox Series X&#124;S |
| [XBSX2 for Game Vault](https://github.com/skitzellez/XBSX2-GameVault) | PlayStation 2 | Xbox Series X&#124;S |
| [RPCS3 for Game Vault](https://github.com/skitzellez/RPCS3-GameVault) | PlayStation 3 (early) | Xbox Series X&#124;S |
| [PPSSPP for Game Vault](https://github.com/skitzellez/PPSSPP-GameVault) | PSP | Xbox Series X&#124;S |
| [Game Vault · PS Vita](https://github.com/skitzellez/Vita-GameVault) | PlayStation Vita (early) | Xbox Series X&#124;S |
| [**Gopher64 for Game Vault**](https://github.com/skitzellez/N64-GameVault) 📍 *you are here* | Nintendo 64 (the accurate choice) | Xbox Series X&#124;S |
| [Dolphin for Game Vault](https://github.com/skitzellez/Dolphin-GameVault) | GameCube, Wii and Triforce arcade | Xbox Series X&#124;S |
| [Game Vault · Wii U (Cemu)](https://github.com/skitzellez/Cemu-GameVault) | Wii U | Xbox Series X&#124;S |
| [Game Vault · Azahar](https://github.com/skitzellez/Azahar-GameVault) | Nintendo 3DS | Xbox Series X&#124;S |
| [Game Vault · Ymir](https://github.com/skitzellez/Ymir-GameVault) | Sega Saturn | Xbox Series X&#124;S |
| [Flycast for Game Vault](https://github.com/skitzellez/Flycast-GameVault) | Dreamcast, and NAOMI, NAOMI 2 and Atomiswave arcade | Xbox Series X&#124;S |
| [RetroArch for Game Vault](https://github.com/skitzellez/RetroArch-GameVault) | Classic consoles, handhelds, computers and arcade (180+ systems) | Xbox Series X&#124;S, Android |
| [Supermodel for Game Vault](https://github.com/skitzellez/Supermodel-GameVault) | Sega Model 3 arcade (inside RetroArch) | Xbox Series X&#124;S |
| [Gambatte for Game Vault](https://github.com/skitzellez/Gambatte-GameVault) | Game Boy link cable in online rooms (inside RetroArch) | Xbox Series X&#124;S, Android |
| [Game Vault · Ikemen GO](https://github.com/skitzellez/IkemenGO-GameVault) | MUGEN fighting games | Xbox Series X&#124;S |
| [Game Vault · OpenBOR](https://github.com/skitzellez/OpenBOR-GameVault) | OpenBOR beat 'em up games | Xbox Series X&#124;S |
| [Game Vault · Visual Pinball](https://github.com/skitzellez/VPinball-GameVault) | Pinball tables | Xbox Series X&#124;S |
| [Game Vault · Flash](https://github.com/skitzellez/Flash-GameVault) | Flash games | Xbox Series X&#124;S |
| [Game Vault · Arcade](https://github.com/skitzellez/Arcade-GameVault) | Windows arcade games (early) | Xbox Series X&#124;S |
| [X1 BOX for Game Vault](https://github.com/skitzellez/x1box-gamevault) | Original Xbox | Android |

**Extras**

| Project | What it is | Runs on |
|---|---|---|
| [gamevault.fyi](https://gamevault.fyi) | The Game Vault website, with a page for every system | Any browser |
| [Install guide](https://gamevault.fyi/guide/) | From a new Xbox to your first game, step by step | Any browser |
| [Compatibility list](https://skitzellez.github.io/game-vault-compatibility/) | How games run, from real player reports | Any browser |
| [Free games](https://github.com/skitzellez/game-vault-free-games) | Freeware and shareware for the FREE GAMES tab | Game Vault |
| [Game Vault · Web](https://github.com/skitzellez/Web-GameVault) | Websites from the WEB menu, with the controller | Xbox Series X&#124;S |
| [Game Vault · Java](https://github.com/skitzellez/Java-GameVault) | Java phone games, and Old School RuneScape through RuneLite (beta) | Xbox Series X&#124;S |
| [Visual Pinball for Xbox](https://github.com/skitzellez/VisualPinball-Xbox) | Visual Pinball X as its own app, without Game Vault | Xbox Series X&#124;S |
| [Fallout 1in2 for Xbox](https://github.com/skitzellez/Fallout1in2-Xbox) | The original Fallout, made for the controller | Xbox Series X&#124;S |
| [Game Vault updates](https://github.com/skitzellez/game-vault-updates) | Data Game Vault reads when it starts | Game Vault |

**💬 Help, news and bug reports:** [gamevault.fyi](https://gamevault.fyi), the [Game Vault Discord](https://discord.gg/RmhhWgguvw) (or this repo's Issues).
Please don't take problems with these builds to the original emulator teams: they don't make or support them.
<!-- gv-family:end -->

## ❤️ Support

Game Vault and its emulators are free and stay free. If you'd like to help, you can support it on **[Patreon](https://www.patreon.com/Skitzelles)**. ❤️
