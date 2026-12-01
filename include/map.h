#ifndef MAP_H
#define MAP_H

#include "common.h"
#include "monster.h"

typedef enum {
    TILE_EMPTY = 0,
    TILE_WALL,
    TILE_DOOR,
    TILE_EXIT
} TileType;

typedef struct {
    TileType tiles[MAP_HEIGHT][MAP_WIDTH];
    Monster monsters[MAX_MONSTERS];
    int monster_count;
} Map;

void map_init(Map* map);
void map_render(Map* map, Vector2 player_pos);
bool map_is_walkable(Map* map, int x, int y);
void map_spawn_monsters(Map* map, int count);
Monster* map_get_monster_at(Map* map, int x, int y);
void map_update_monsters(Map* map, Vector2 player_pos);
void map_remove_dead_monsters(Map* map);

#endif // MAP_H
