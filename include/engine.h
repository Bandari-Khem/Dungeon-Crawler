#ifndef ENGINE_H
#define ENGINE_H

#include "player.h"
#include "map.h"
#include "monster.h"

typedef enum {
    GAME_STATE_PLAYING = 0,
    GAME_STATE_COMBAT,
    GAME_STATE_GAME_OVER,
    GAME_STATE_VICTORY
} GameState;

typedef struct {
    Player player;
    Map map;
    bool is_running;
    GameState state;
    Monster* current_enemy;  // Monster in combat
    char message_log[10][80]; // Last 10 messages
    int message_count;
} GameEngine;

void engine_init(GameEngine* engine);
void engine_run(GameEngine* engine);
void engine_handle_input(GameEngine* engine);
void engine_update(GameEngine* engine);
void engine_render(GameEngine* engine);
void engine_add_message(GameEngine* engine, const char* msg);
void engine_combat(GameEngine* engine, Monster* monster);
void engine_game_over(GameEngine* engine);
void engine_victory(GameEngine* engine);

#endif // ENGINE_H
