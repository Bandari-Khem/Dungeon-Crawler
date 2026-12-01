# Terminal Dungeon Crawler

A modular, cross-platform terminal-based dungeon crawler written in pure C.

## Project Structure
- `src/`: Source code (.c files)
- `include/`: Header files (.h files)
- `bin/`: Compiled executable
- `Makefile`: Build system (GCC/Clang)
- `build.bat` / `build.ps1`: Windows MSVC build scripts

## Features
- ✅ Cross-platform terminal handling (Windows/Unix)
- ✅ WASD movement with collision detection
- ✅ Static dungeon map with walls and exit
- ✅ **Turn-based combat system**
- ✅ **Monsters (5 types: Goblin, Orc, Skeleton, Troll, Dragon)**
- ✅ **Monster AI (3 behaviors: Passive, Aggressive, Guardian)**
- ✅ **Message log (last 10 events)**
- ✅ **Game Over / Victory states with restart option**
- ✅ Colored rendering (ANSI on Unix, Windows 10+ support)
- [ ] Procedural dungeon generation
- [ ] Items and Inventory
- [ ] Save/Load system
- [ ] Multiple levels / stairs

## Requirements
- C compiler (gcc, clang, or MSVC)
- Make (optional, for Makefile build)
- Windows 10+ for ANSI color support (or use build.bat/build.ps1)

## How to Build

### Windows (MSVC)
```cmd
build.bat
```
Or PowerShell:
```powershell
.\build.ps1
```

### Linux/macOS (GCC/Clang)
```bash
make
```

## How to Run
```bash
# Windows
bin\dungeon_crawler.exe

# Linux/macOS
./bin/dungeon_crawler
```

## Controls
| Key | Action |
|-----|--------|
| `W` `A` `S` `D` | Move up/left/down/right |
| `Q` | Quit game |
| `A` | Attack (in combat) |
| `F` | Flee (in combat, 50% chance) |
| `Y` | Restart (on Game Over) |

## Gameplay
- You are the green `@` symbol
- Find the cyan `E` (exit) to win
- Monsters (`g`, `O`, `s`, `T`, `D`) roam the dungeon
- Walk into a monster to enter combat
- Combat is turn-based: you attack, then monster counterattacks
- Damage = max(1, Attacker's ATK - Defender's DEF)
- Monsters have different AI: some hunt you, some guard areas, some wait
- Message log at bottom shows recent events
