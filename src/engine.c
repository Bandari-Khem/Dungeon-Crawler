#include "engine.h"
#include "monster.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void engine_init(GameEngine* engine) {
    srand((unsigned int)time(NULL));
    player_init(&engine->player);
    map_init(&engine->map);
    engine->is_running = true;
    engine->state = GAME_STATE_PLAYING;
    engine->current_enemy = NULL;
    engine->message_count = 0;
    for (int i = 0; i < 10; i++) {
        engine->message_log[i][0] = '\0';
    }
    engine_add_message(engine, "Welcome to the Dungeon! Find the exit (E).");
    engine_add_message(engine, "Monsters roam the halls. Be careful!");
}

void engine_run(GameEngine* engine) {
    while (engine->is_running) {
        engine_render(engine);
        engine_handle_input(engine);
        engine_update(engine);
    }
}

void engine_add_message(GameEngine* engine, const char* msg) {
    // Shift messages up if full
    if (engine->message_count >= 10) {
        for (int i = 0; i < 9; i++) {
            strcpy(engine->message_log[i], engine->message_log[i + 1]);
        }
        engine->message_count = 9;
    }
    strncpy(engine->message_log[engine->message_count], msg, 79);
    engine->message_log[engine->message_count][79] = '\0';
    engine->message_count++;
}

void engine_handle_input(GameEngine* engine) {
    if (engine->state == GAME_STATE_COMBAT) {
        // Combat input handling
        char input = get_input();
        input = tolower(input);

        switch (input) {
            case 'a': // Attack
                engine_combat(engine, engine->current_enemy);
                break;
            case 'f': // Flee (50% chance)
                if (rand() % 2 == 0) {
                    engine_add_message(engine, "You fled from combat!");
                    engine->state = GAME_STATE_PLAYING;
                    engine->current_enemy = NULL;
                } else {
                    engine_add_message(engine, "Failed to flee!");
                    // Monster gets free attack
                    if (engine->current_enemy && monster_is_alive(engine->current_enemy)) {
                        int dmg = engine->current_enemy->attack - engine->player.attack / 2; // Simple defense
                        if (dmg < 1) dmg = 1;
                        engine->player.health -= dmg;
                        char msg[80];
                        snprintf(msg, 80, "%s attacks for %d damage!", monster_get_name(engine->current_enemy->type), dmg);
                        engine_add_message(engine, msg);
                        if (engine->player.health <= 0) {
                            engine_game_over(engine);
                        }
                    }
                }
                break;
            default:
                break;
        }
        return;
    }

    if (engine->state == GAME_STATE_GAME_OVER || engine->state == GAME_STATE_VICTORY) {
        char input = get_input();
        input = tolower(input);
        if (input == 'q' || input == 'r') {
            engine->is_running = false;
        } else if (input == 'y' && engine->state == GAME_STATE_GAME_OVER) {
            // Restart
            engine_init(engine);
        }
        return;
    }

    // Normal gameplay input
    char input = get_input();
    input = tolower(input);

    int dx = 0, dy = 0;

    switch (input) {
        case 'w': dy = -1; break;
        case 's': dy = 1; break;
        case 'a': dx = -1; break;
        case 'd': dx = 1; break;
        case 'q': engine->is_running = false; break;
        default: break;
    }

    if (dx != 0 || dy != 0) {
        int next_x = engine->player.position.x + dx;
        int next_y = engine->player.position.y + dy;

        // Check for monster at target position
        Monster* target = map_get_monster_at(&engine->map, next_x, next_y);
        if (target && monster_is_alive(target)) {
            // Enter combat!
            engine->state = GAME_STATE_COMBAT;
            engine->current_enemy = target;
            char msg[80];
            snprintf(msg, 80, "A %s blocks your path! (A)ttack or (F)lee?", monster_get_name(target->type));
            engine_add_message(engine, msg);
        } else if (map_is_walkable(&engine->map, next_x, next_y)) {
            player_move(&engine->player, dx, dy);
        }
    }
}

void engine_combat(GameEngine* engine, Monster* monster) {
    if (!monster || !monster_is_alive(monster)) return;

    // Player attacks
    int player_dmg = engine->player.attack - monster->defense;
    if (player_dmg < 1) player_dmg = 1;
    monster_take_damage(monster, player_dmg);

    char msg[80];
    snprintf(msg, 80, "You hit the %s for %d damage!", monster_get_name(monster->type), player_dmg);
    engine_add_message(engine, msg);

    if (!monster_is_alive(monster)) {
        snprintf(msg, 80, "You killed the %s! Gained %d XP.", monster_get_name(monster->type), monster->xp_reward);
        engine_add_message(engine, msg);
        engine->state = GAME_STATE_PLAYING;
        engine->current_enemy = NULL;
        return;
    }

    // Monster counterattacks
    int monster_dmg = monster->attack - engine->player.attack / 3; // Player defense based on attack
    if (monster_dmg < 1) monster_dmg = 1;
    engine->player.health -= monster_dmg;

    snprintf(msg, 80, "%s hits you for %d damage!", monster_get_name(monster->type), monster_dmg);
    engine_add_message(engine, msg);

    if (engine->player.health <= 0) {
        engine_game_over(engine);
    }
}

void engine_game_over(GameEngine* engine) {
    engine->state = GAME_STATE_GAME_OVER;
    engine->is_running = true; // Keep running to show game over screen
    engine_add_message(engine, "=== GAME OVER ===");
    engine_add_message(engine, "You have perished in the dungeon.");
    engine_add_message(engine, "Press (Y) to restart or (Q) to quit.");
}

void engine_victory(GameEngine* engine) {
    engine->state = GAME_STATE_VICTORY;
    engine->is_running = true; // Keep running to show victory screen
    engine_add_message(engine, "=== VICTORY ===");
    engine_add_message(engine, "You found the exit and escaped the dungeon!");
    engine_add_message(engine, "Press (Q) to quit.");
}

void engine_update(GameEngine* engine) {
    if (engine->state != GAME_STATE_PLAYING) return;

    // Update monsters (they move on their turn)
    map_update_monsters(&engine->map, engine->player.position);

    // Check if player reached exit
    if (engine->map.tiles[engine->player.position.y][engine->player.position.x] == TILE_EXIT) {
        engine_victory(engine);
    }

    // Check if player walked into a monster (monster moved onto player)
    Monster* m = map_get_monster_at(&engine->map, engine->player.position.x, engine->player.position.y);
    if (m && monster_is_alive(m)) {
        engine->state = GAME_STATE_COMBAT;
        engine->current_enemy = m;
        char msg[80];
        snprintf(msg, 80, "A %s attacks you! (A)ttack or (F)lee?", monster_get_name(m->type));
        engine_add_message(engine, msg);
    }
}

void engine_render(GameEngine* engine) {
    clear_screen();
    printf("--- DUNGEON CRAWLER ---\n");
    printf("HP: %d/%d  ATK: %d\n", engine->player.health, engine->player.max_health, engine->player.attack);

    if (engine->state == GAME_STATE_COMBAT && engine->current_enemy) {
        Monster* m = engine->current_enemy;
        printf("COMBAT: %s  HP: %d/%d\n", monster_get_name(m->type), m->health, m->max_health);
        printf("Controls: (A)ttack  (F)lee\n\n");
    } else {
        printf("Controls: WASD to move, Q to quit\n\n");
    }

    map_render(&engine->map, engine->player.position);

    // Message log
    printf("\n--- Messages ---\n");
    for (int i = 0; i < engine->message_count; i++) {
        printf("%s\n", engine->message_log[i]);
    }

    // Game over / victory overlay
    if (engine->state == GAME_STATE_GAME_OVER) {
        printf("\n=== GAME OVER ===\n");
        printf("You died at level 1.\n");
        printf("Press (Y) to restart or (Q) to quit.\n");
    } else if (engine->state == GAME_STATE_VICTORY) {
        printf("\n=== VICTORY ===\n");
        printf("You escaped the dungeon!\n");
        printf("Press (Q) to quit.\n");
    }
}
