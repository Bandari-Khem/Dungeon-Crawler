#include "map.h"
#include <stdlib.h>
#include <time.h>

void map_init(Map* map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                map->tiles[y][x] = TILE_WALL;
            } else {
                map->tiles[y][x] = TILE_EMPTY;
            }
        }
    }
    // Add some random walls for now
    map->tiles[5][5] = TILE_WALL;
    map->tiles[5][6] = TILE_WALL;
    map->tiles[5][7] = TILE_WALL;

    map->tiles[MAP_HEIGHT-2][MAP_WIDTH-2] = TILE_EXIT;

    map->monster_count = 0;
    map_spawn_monsters(map, 10);
}

void map_render(Map* map, Vector2 player_pos) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player_pos.x && y == player_pos.y) {
                printf(COLOR_GREEN "@" COLOR_RESET);
            } else {
                Monster* m = map_get_monster_at(map, x, y);
                if (m && monster_is_alive(m)) {
                    // Print monster with its color
                    const char* colors[] = {
                        COLOR_RESET, COLOR_RED, COLOR_GREEN, COLOR_YELLOW,
                        COLOR_BLUE, COLOR_MAGENTA, COLOR_CYAN, COLOR_WHITE
                    };
                    printf("%s%c%s", colors[m->color], m->symbol, COLOR_RESET);
                } else {
                    switch (map->tiles[y][x]) {
                        case TILE_WALL:
                            printf("#");
                            break;
                        case TILE_EXIT:
                            printf(COLOR_CYAN "E" COLOR_RESET);
                            break;
                        default:
                            printf(".");
                            break;
                    }
                }
            }
        }
        printf("\n");
    }
}

bool map_is_walkable(Map* map, int x, int y) {
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return false;
    if (map->tiles[y][x] == TILE_WALL) return false;

    // Check if a living monster occupies this tile
    Monster* m = map_get_monster_at(map, x, y);
    if (m && monster_is_alive(m)) return false;

    return true;
}

void map_spawn_monsters(Map* map, int count) {
    int spawned = 0;
    int attempts = 0;
    int max_attempts = count * 10;

    while (spawned < count && attempts < max_attempts && map->monster_count < MAX_MONSTERS) {
        int x = 1 + rand() % (MAP_WIDTH - 2);
        int y = 1 + rand() % (MAP_HEIGHT - 2);

        // Don't spawn on walls, exit, player start, or other monsters
        if (map_is_walkable(map, x, y) && !(x == 1 && y == 1) &&
            !(x == MAP_WIDTH - 2 && y == MAP_HEIGHT - 2)) {

            // Pick random monster type based on depth (for now, just random)
            MonsterType type;
            int r = rand() % 100;
            if (r < 40) type = MONSTER_GOBLIN;
            else if (r < 65) type = MONSTER_ORC;
            else if (r < 80) type = MONSTER_SKELETON;
            else if (r < 90) type = MONSTER_TROLL;
            else type = MONSTER_DRAGON;

            monster_init(&map->monsters[map->monster_count], type, x, y);
            map->monster_count++;
            spawned++;
        }
        attempts++;
    }
}

Monster* map_get_monster_at(Map* map, int x, int y) {
    for (int i = 0; i < map->monster_count; i++) {
        Monster* m = &map->monsters[i];
        if (monster_is_alive(m) && m->position.x == x && m->position.y == y) {
            return m;
        }
    }
    return NULL;
}

void map_update_monsters(Map* map, Vector2 player_pos) {
    for (int i = 0; i < map->monster_count; i++) {
        Monster* m = &map->monsters[i];
        if (monster_is_alive(m)) {
            monster_ai(m, player_pos, map);
        }
    }
    // Remove dead monsters after all have moved
    map_remove_dead_monsters(map);
}

void map_remove_dead_monsters(Map* map) {
    int write_idx = 0;
    for (int i = 0; i < map->monster_count; i++) {
        if (monster_is_alive(&map->monsters[i])) {
            if (write_idx != i) {
                map->monsters[write_idx] = map->monsters[i];
            }
            write_idx++;
        }
    }
    map->monster_count = write_idx;
}
