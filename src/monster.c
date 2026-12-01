#include "monster.h"
#include "map.h"
#include <stdlib.h>
#include <math.h>

static const int MONSTER_COLORS[] = {
    2,   // Goblin - Green
    1,   // Orc - Red
    7,   // Skeleton - White
    3,   // Troll - Yellow
    5    // Dragon - Magenta
};

static const char MONSTER_SYMBOLS[] = {
    'g', // Goblin
    'O', // Orc
    's', // Skeleton
    'T', // Troll
    'D'  // Dragon
};

void monster_init(Monster* monster, MonsterType type, int x, int y) {
    monster->position.x = x;
    monster->position.y = y;
    monster->spawn_pos.x = x;
    monster->spawn_pos.y = y;
    monster->type = type;
    monster->alive = true;

    switch (type) {
        case MONSTER_GOBLIN:
            monster->max_health = 20;
            monster->attack = 5;
            monster->defense = 1;
            monster->xp_reward = 10;
            monster->ai_type = AI_AGGRESSIVE;
            break;
        case MONSTER_ORC:
            monster->max_health = 40;
            monster->attack = 10;
            monster->defense = 3;
            monster->xp_reward = 25;
            monster->ai_type = AI_AGGRESSIVE;
            break;
        case MONSTER_SKELETON:
            monster->max_health = 30;
            monster->attack = 8;
            monster->defense = 2;
            monster->xp_reward = 20;
            monster->ai_type = AI_PASSIVE;
            break;
        case MONSTER_TROLL:
            monster->max_health = 60;
            monster->attack = 12;
            monster->defense = 5;
            monster->xp_reward = 50;
            monster->ai_type = AI_GUARDIAN;
            break;
        case MONSTER_DRAGON:
            monster->max_health = 100;
            monster->attack = 20;
            monster->defense = 10;
            monster->xp_reward = 100;
            monster->ai_type = AI_GUARDIAN;
            break;
    }

    monster->health = monster->max_health;
    monster->symbol = MONSTER_SYMBOLS[type];
    monster->color = MONSTER_COLORS[type];
}

void monster_take_damage(Monster* monster, int damage) {
    monster->health -= damage;
    if (monster->health < 0) monster->health = 0;
}

bool monster_is_alive(Monster* monster) {
    return monster->alive && monster->health > 0;
}

void monster_ai(Monster* monster, Vector2 player_pos, Map* map) {
    if (!monster_is_alive(monster)) return;

    int dx = player_pos.x - monster->position.x;
    int dy = player_pos.y - monster->position.y;
    int dist = abs(dx) + abs(dy); // Manhattan distance

    int move_x = 0, move_y = 0;

    switch (monster->ai_type) {
        case AI_PASSIVE:
            // Only attack if adjacent, don't move
            if (dist == 1) {
                // Adjacent - combat handled by engine
            }
            break;

        case AI_AGGRESSIVE:
            // Move toward player if within range (e.g., 10 tiles)
            if (dist <= 10 && dist > 1) {
                if (abs(dx) > abs(dy)) {
                    move_x = (dx > 0) ? 1 : -1;
                } else {
                    move_y = (dy > 0) ? 1 : -1;
                }
            } else if (dist == 1) {
                // Adjacent - combat handled by engine
            }
            break;

        case AI_GUARDIAN:
            // Stay near spawn point, return if too far
            int spawn_dist = abs(monster->position.x - monster->spawn_pos.x) +
                            abs(monster->position.y - monster->spawn_pos.y);

            if (dist == 1) {
                // Adjacent to player - attack
            } else if (spawn_dist > 5) {
                // Too far from spawn - return
                int sdx = monster->spawn_pos.x - monster->position.x;
                int sdy = monster->spawn_pos.y - monster->position.y;
                if (abs(sdx) > abs(sdy)) {
                    move_x = (sdx > 0) ? 1 : -1;
                } else {
                    move_y = (sdy > 0) ? 1 : -1;
                }
            } else if (dist <= 6) {
                // Player in range - move toward
                if (abs(dx) > abs(dy)) {
                    move_x = (dx > 0) ? 1 : -1;
                } else {
                    move_y = (dy > 0) ? 1 : -1;
                }
            }
            break;
    }

    // Attempt to move
    if (move_x != 0 || move_y != 0) {
        int next_x = monster->position.x + move_x;
        int next_y = monster->position.y + move_y;

        // Don't move onto player
        if (next_x == player_pos.x && next_y == player_pos.y) {
            return; // Combat will handle this
        }

        if (map_is_walkable(map, next_x, next_y)) {
            // Check if another monster occupies the tile
            bool occupied = false;
            // This will be checked by the engine when moving all monsters
            monster->position.x = next_x;
            monster->position.y = next_y;
        }
    }
}

int monster_get_color(Monster* monster) {
    return MONSTER_COLORS[monster->type];
}

const char* monster_get_name(MonsterType type) {
    switch (type) {
        case MONSTER_GOBLIN: return "Goblin";
        case MONSTER_ORC: return "Orc";
        case MONSTER_SKELETON: return "Skeleton";
        case MONSTER_TROLL: return "Troll";
        case MONSTER_DRAGON: return "Dragon";
        default: return "Unknown";
    }
}