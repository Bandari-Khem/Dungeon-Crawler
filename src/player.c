#include "player.h"

void player_init(Player* player) {
    player->position.x = 1;
    player->position.y = 1;
    player->health = 100;
    player->max_health = 100;
    player->attack = 10;
}

void player_move(Player* player, int dx, int dy) {
    player->position.x += dx;
    player->position.y += dy;
}
