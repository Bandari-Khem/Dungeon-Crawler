# Dungeon Crawler - Progress Tracker

## Project Overview
A modular, cross-platform terminal-based dungeon crawler written in pure C.

**Started:** 2026-12-01  
**Language:** C11  
**Platforms:** Windows (MSVC), Linux/macOS (GCC/Clang)  
**Build Systems:** Makefile, build.bat, build.ps1

---

## ✅ Completed Features

### 1. Project Infrastructure
| Component | Files | Description |
|-----------|-------|-------------|
| **Directory Structure** | `src/`, `include/`, `bin/` | Modular separation of source, headers, and binaries |
| **Build System (Make)** | `Makefile` | GCC/Clang build with auto-discovery of sources, object compilation, linking |
| **Build System (MSVC)** | `build.bat`, `build.ps1` | Windows-native MSVC compilation with vcvars setup |
| **Common Definitions** | `include/common.h` | Shared types (`Vector2`), constants (`MAP_WIDTH`, `MAP_HEIGHT`), cross-platform I/O declarations, ANSI color codes |

### 2. Cross-Platform Terminal I/O (`utils.c` / `common.h`)
| Function | Description |
|----------|-------------|
| `clear_screen()` | Clears terminal: `system("cls")` on Windows, ANSI `\033[H\033[J` on Unix |
| `get_input()` | Non-blocking single-char input: `_getch()` on Windows, raw `termios` on Unix |

**Defines:** `COLOR_RESET`, `COLOR_RED`, `COLOR_GREEN`, `COLOR_YELLOW`, `COLOR_BLUE`, `COLOR_MAGENTA`, `COLOR_CYAN`, `COLOR_WHITE`

### 3. Map System (`map.h` / `map.c`)
| Type/Function | Description |
|---------------|-------------|
| `TileType` | Enum: `TILE_EMPTY=0`, `TILE_WALL`, `TILE_DOOR`, `TILE_EXIT` |
| `Map` | Struct containing `TileType tiles[MAP_HEIGHT][MAP_WIDTH]` (40×20) + `Monster monsters[MAX_MONSTERS]` + `int monster_count` |
| `map_init(Map*)` | Initializes border walls, empty interior, 3 test walls at (5,5)-(5,7), exit at bottom-right, spawns 10 random monsters |
| `map_render(Map*, Vector2 player_pos)` | Renders map with player overlay (`@` in green), walls (`#`), exit (`E` in cyan), floor (`.`), monsters with colored symbols |
| `map_is_walkable(Map*, int x, int y)` | Bounds check + returns `false` for `TILE_WALL` or living monster |
| `map_spawn_monsters(Map*, int count)` | Randomly places monsters on walkable tiles (not player start, not exit) |
| `map_get_monster_at(Map*, int x, int y)` | Returns pointer to living monster at position, or NULL |
| `map_update_monsters(Map*, Vector2 player_pos)` | Runs AI for all living monsters |
| `map_remove_dead_monsters(Map*)` | Compacts monster array, removes dead monsters |

### 4. Monster System (`monster.h` / `monster.c`) ✨ **NEW**
| Type/Function | Description |
|---------------|-------------|
| `MonsterType` | Enum: `GOBLIN`, `ORC`, `SKELETON`, `TROLL`, `DRAGON` with different stats |
| `AIType` | Enum: `PASSIVE` (stationary), `AGGRESSIVE` (hunts player), `GUARDIAN` (defends spawn area) |
| `Monster` | Struct: position, health/max, attack, defense, XP reward, symbol, color, type, AI type, alive flag, spawn position |
| `monster_init(Monster*, MonsterType, int x, int y)` | Initializes monster with type-specific stats and AI |
| `monster_take_damage(Monster*, int)` | Reduces health, clamps at 0 |
| `monster_is_alive(Monster*)` | Returns true if alive and health > 0 |
| `monster_ai(Monster*, Vector2 player_pos, Map*)` | AI behavior based on type: movement toward player, guardian return-to-spawn |
| `monster_get_name(MonsterType)` | Returns display name for monster type |

### 5. Player System (`player.h` / `player.c`)
| Type/Function | Description |
|---------------|-------------|
| `Player` | Struct: `Vector2 position`, `int health`, `int max_health`, `int attack` |
| `player_init(Player*)` | Spawns at (1,1), 100/100 HP, 10 attack |
| `player_move(Player*, int dx, int dy)` | Simple position offset (collision handled by engine) |

### 6. Game Engine (`engine.h` / `engine.c`) ✨ **ENHANCED**
| Type/Function | Description |
|---------------|-------------|
| `GameState` | Enum: `PLAYING`, `COMBAT`, `GAME_OVER`, `VICTORY` |
| `GameEngine` | Struct: `Player player`, `Map map`, `bool is_running`, `GameState state`, `Monster* current_enemy`, `char message_log[10][80]`, `int message_count` |
| `engine_init(GameEngine*)` | Initializes player, map, RNG seed, message log, welcome messages |
| `engine_run(GameEngine*)` | Main loop: `render → handle_input → update` while running |
| `engine_handle_input(GameEngine*)` | State-aware: movement in PLAYING, (A)ttack/(F)lee in COMBAT, restart/quit in GAME_OVER/VICTORY |
| `engine_combat(GameEngine*, Monster*)` | Turn-based: player attacks → monster counterattacks; damage = max(1, ATK - DEF); handles death |
| `engine_game_over(GameEngine*)` | Sets state to GAME_OVER, shows death message, offers restart |
| `engine_victory(GameEngine*)` | Sets state to VICTORY, shows win message |
| `engine_update(GameEngine*)` | Updates monsters, checks exit, checks monster-on-player collision |
| `engine_render(GameEngine*)` | Renders map, HP/ATK, combat UI, message log, state overlays |
| `engine_add_message(GameEngine*, const char*)` | Adds message to circular log buffer |

### 7. Entry Point (`main.c`)
Creates `GameEngine`, initializes, runs game loop.

---

## 🎮 Current Gameplay State (v0.2.0)
- **Map:** 40×20, bordered by walls, 3 interior walls at row 5, exit at (38,18)
- **Player:** Green `@` at (1,1), 100 HP, 10 ATK
- **Monsters:** 10 random monsters (Goblins, Orcs, Skeletons, Trolls, Dragons) with colored symbols
- **Controls:** WASD move, Q quit, (A)ttack/(F)lee in combat, Y restart on death
- **Combat:** Turn-based, player attacks first, monster counterattacks, damage = max(1, ATK - DEF)
- **AI:** Aggressive monsters hunt player within 10 tiles; Guardians defend spawn; Passive only attack if adjacent
- **Win Condition:** Reach exit tile `E` (cyan)
- **Loss Condition:** HP ≤ 0 → Game Over screen with restart option
- **Message Log:** Shows last 10 events (combat, movement, system messages)

---

## ❌ Planned Features (Priority Order)

### Phase 2: Items & Progression (MEDIUM PRIORITY)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Item System** | `Item` struct + `item.h/.c` | Types: `ITEM_POTION`, `ITEM_WEAPON`, `ITEM_ARMOR`, `ITEM_GOLD`; effects: heal, +ATK, +DEF |
| **Inventory** | `Item inventory[INVENTORY_SIZE]` in Player | Fixed-size array, add/remove/use functions |
| **Item Pickup** | Auto-pickup on walk-over | `engine_update()` checks tile for item, adds to inventory |
| **Item Usage** | 'i' key opens inventory, '1-9' uses item | Consume potions, equip weapons/armor |

### Phase 3: Procedural Generation (MEDIUM PRIORITY)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Room Generator** | `map_generate_rooms(Map*, int min_rooms, int max_rooms)` | Random rectangular rooms, non-overlapping |
| **Corridor Connector** | `map_connect_rooms(Map*)` | L-shaped corridors between room centers |
| **Entity Placement** | `map_place_entities(Map*, Monster*, Item*)` | Spawn monsters/items in rooms (not corridors) |
| **Exit Placement** | Stairs down in furthest room | Replace static exit with level transition |

### Phase 4: Persistence & Depth (LOWER PRIORITY)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Save System** | `save_game(GameEngine*, const char*)` | Serialize player, map, monsters, level to binary file |
| **Load System** | `load_game(GameEngine*, const char*)` | Deserialize and restore game state |
| **Multiple Levels** | `int current_level` in GameEngine | Stair tiles (`>`), level transition, difficulty scaling |
| **Level Scaling** | Monster stats × level factor | HP/ATK increase per level |

### Phase 5: Polish (NICE TO HAVE)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Help Screen** | '?' key shows controls/legend | Overlay with keybindings, tile legend |
| **Color Themes** | Theme struct + selector | Classic, high-contrast, dark/light variants |
| **Score System** | Gold + monsters killed + levels | Final score on win/death |

### Phase 2: Items & Progression (MEDIUM PRIORITY)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Item System** | `Item` struct + `item.h/.c` | Types: `ITEM_POTION`, `ITEM_WEAPON`, `ITEM_ARMOR`, `ITEM_GOLD`; effects: heal, +ATK, +DEF |
| **Inventory** | `Item inventory[INVENTORY_SIZE]` in Player | Fixed-size array, add/remove/use functions |
| **Item Pickup** | Auto-pickup on walk-over | `engine_update()` checks tile for item, adds to inventory |
| **Item Usage** | 'i' key opens inventory, '1-9' uses item | Consume potions, equip weapons/armor |

### Phase 3: Procedural Generation (MEDIUM PRIORITY)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Room Generator** | `map_generate_rooms(Map*, int min_rooms, int max_rooms)` | Random rectangular rooms, non-overlapping |
| **Corridor Connector** | `map_connect_rooms(Map*)` | L-shaped corridors between room centers |
| **Entity Placement** | `map_place_entities(Map*, Monster*, Item*)` | Spawn monsters/items in rooms (not corridors) |
| **Exit Placement** | Stairs down in furthest room | Replace static exit with level transition |

### Phase 4: Persistence & Depth (LOWER PRIORITY)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Save System** | `save_game(GameEngine*, const char*)` | Serialize player, map, monsters, level to binary file |
| **Load System** | `load_game(GameEngine*, const char*)` | Deserialize and restore game state |
| **Multiple Levels** | `int current_level` in GameEngine | Stair tiles (`>`), level transition, difficulty scaling |
| **Level Scaling** | Monster stats × level factor | HP/ATK increase per level |

### Phase 5: Polish (NICE TO HAVE)
| Feature | Definition | Description |
|---------|------------|-------------|
| **Message Log** | Circular buffer of last N messages | Combat logs, pickup notifications, system messages |
| **Help Screen** | '?' key shows controls/legend | Overlay with keybindings, tile legend |
| **Color Themes** | Theme struct + selector | Classic, high-contrast, dark/light variants |
| **Score System** | Gold + monsters killed + levels | Final score on win/death |

---

## 📋 Next Immediate Task
**Implement Phase 1: Monster System + Turn-Based Combat**
1. Create `include/monster.h` and `src/monster.c`
2. Add monster array to `Map` struct
3. Implement spawning in `map_init()`
4. Add combat logic to `engine.c`
5. Handle monster turns (simple AI: move toward player if adjacent, else wait)
6. Add game over on player death

---

## 🔧 Technical Notes
- **Memory:** All static allocation (no malloc) for simplicity
- **Max Monsters:** Define `MAX_MONSTERS` (e.g., 50)
- **Max Items:** Define `MAX_ITEMS` (e.g., 30)
- **Inventory Size:** Define `INVENTORY_SIZE` (e.g., 20)
- **Colors:** Use ANSI codes from `common.h` for cross-platform color
- **Random:** Use `rand()` / `srand(time(NULL))` in `engine_init()`

---

## 📝 Change Log
| Date | Version | Changes |
|------|---------|---------|
| 2026-12-01 | 0.1.0 | Initial project structure, terminal I/O, map, player, engine, build systems |
| 2026-12-01 | 0.1.1 | Created progress.md tracker |
| 2026-12-01 | 0.2.0 | **Phase 1 Complete**: Monster system (5 types, 3 AI behaviors), turn-based combat, message log, game over/victory states, monster spawning, colored monster rendering |