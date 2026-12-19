
<div align="center">

<img src="Installer/RealmKeepers.ico" width="140" alt="Realm Keepers icon">

# Realm Keepers: The Lost Magic

**A magical Sokoban-inspired puzzle adventure**

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Cocos2d-x](https://img.shields.io/badge/Cocos2d--x-3.17.2-blue?style=flat-square)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D4?style=flat-square)
![Version](https://img.shields.io/badge/Version-1.0.0-green?style=flat-square)

[About](#about-the-game) · [Features](#features) · [Download](#download-and-installation) · [Controls](#controls) · [Screenshots](#screenshots)

</div>

![Main Menu](Screenshots/main_menu.png)

## About the Game

Realm Keepers: The Lost Magic is a fantasy-themed
puzzle game inspired by classic Sokoban mechanics,
developed in C++ using the Cocos2d-x game engine.

The magic of two enchanted realms has been lost.
Choose Lumi or Lio and restore it by solving puzzles,
moving magical objects and matching them with
their corresponding targets.

Explore two magical worlds, complete increasingly
challenging levels and earn stars by solving
puzzles efficiently.

## Features

- 20 handcrafted puzzle levels
- Two unique magical worlds
- Two playable characters: Lumi and Lio
- Color-matching puzzle mechanics
- Deadlock detection using reverse BFS
- Undo and restart functionality
- Three-star rating system
- Progressive level and world unlocking
- Automatic progress saving and restoration
- Character and object animations
- Background music and sound effects
- Fullscreen and windowed modes
- Offline gameplay

## Game Worlds

### Enchanted Garden

Restore the magic of nature by moving colorful
seeds to their matching flowerbeds.

![Enchanted Garden](Screenshots/enchanted_garden.png)

### Crystal Dungeon

Explore a mysterious underground realm and
activate magical crystals by moving them onto
their corresponding platforms.

![Crystal Dungeon](Screenshots/crystal_dungeon.png)

## Download and Installation

Download the Windows installer from the
[Releases](../../releases) section.

1. Download `RealmKeepers_Setup_1.0.0.exe`.
2. Run the installer.
3. Follow the installation instructions.
4. Launch the game using the created shortcut.

The installer includes the required Microsoft
Visual C++ runtime packages.

### Target Platform

- Windows 10 / Windows 11
- x86 application, compatible with x64 Windows
- OpenGL-compatible graphics
- Keyboard and mouse

No internet connection is required for gameplay.

## Controls

| Key | Action |
| --- | --- |
| Arrow keys / WASD | Move character |
| Z | Undo last move |
| R | Restart level |
| P / Esc | Pause |
| F11 | Toggle fullscreen |

## Game Mechanics

The player moves objects across a grid-based
game field. Each object must be placed on a
target of the corresponding color.

The game detects static deadlock situations
using reverse breadth-first search (BFS).
If an object cannot reach a matching target,
the player is notified and can undo the last
move or restart the level.

The star rating is calculated by comparing
the player's move count with the reference
number of moves for each level.

## Screenshots

| Character Selection | World Selection |
| --- | --- |
| ![Characters](Screenshots/character_selection.png) | ![Worlds](Screenshots/world_selection.png) |

| Victory | Deadlock Detection |
| --- | --- |
| ![Victory](Screenshots/victory.png) | ![Deadlock](Screenshots/deadlock_detection.png) |

## Technologies

- C++
- Cocos2d-x 3.17.2
- Microsoft Visual Studio 2026
- OpenGL
- Inno Setup

## Project Structure

| Directory | Description |
| --- | --- |
| Classes/Audio | Music and sound management |
| Classes/Game | Game logic, levels and progress |
| Classes/Scenes | Game scenes and interaction |
| Classes/UI | User interface components |
| Resources | Graphics, animations, fonts and audio |
| proj.win32 | Visual Studio project files |
| Installer | Inno Setup script and icon |
| Screenshots | Game screenshots |

## Building from Source

The Cocos2d-x engine is not included in this repository.

Requirements:

- Visual Studio 2026 with Desktop development with C++
- MSVC v145 toolset
- Windows SDK
- Cocos2d-x 3.17.2 with external dependencies

Build procedure:

1. Clone this repository.
2. Obtain Cocos2d-x 3.17.2 and its external dependencies.
3. Place the engine in the `cocos2d` directory
   at the repository root.
4. Open `proj.win32/BloomKeeper.sln`.
5. Select the Release and Win32 configuration.
6. Build the solution.

The expected build output is located in
`proj.win32/Release.win32`.

The distributed release uses a rebuilt x86
Release version of libuv 1.23.1 to avoid
dependencies on the Visual C++ debug runtime.

Additional engine configuration or toolset
adjustments may be required. Building from
a fresh clone has not yet been independently
verified.

## Developer

**Yana Borysenko**

Developed as a university coursework project.

## Third-Party Components

Cocos2d-x and other third-party libraries and
assets are subject to their respective licenses.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)
for additional information.
