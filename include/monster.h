#ifndef MONSTER_H
#define MONSTER_H

#include "common.h"

#define MAX_MONSTERS 50

// Forward declaration to avoid circular dependency
struct Map;

typedef enum {
    MONSTER_GOBLIN = 0,
    MONSTER_ORC,
    MONSTER_SKELETON,
    MONSTER_TROLL,
    MONSTER_DRAGON
} MonsterType;

typedef enum {
    AI_PASSIVE = 0,    // Doesn't move, only attacks if adjacent
    AI_AGGRESSIVE,     // Moves toward player when in range
    AI_GUARDIAN        // Stays near spawn point, defends area
} AIType;

typedef struct {
    Vector2 position;
    int health;
    int max_health;
    int attack;
    int defense;
    int xp_reward;
    char symbol;
    int color;        // ANSI color code index
    MonsterType type;
    AIType ai_type;
    bool alive;
    Vector2 spawn_pos; // For guardian AI
} Monster;

void monster_init(Monster* monster, MonsterType type, int x, int y);
void monster_take_damage(Monster* monster, int damage);
bool monster_is_alive(Monster* monster);
void monster_ai(Monster* monster, Vector2 player_pos, struct Map* map);
int monster_get_color(Monster* monster);
const char* monster_get_name(MonsterType type);

#endif // MONSTER_H