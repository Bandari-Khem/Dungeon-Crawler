#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"

typedef struct {
    Vector2 position;
    int health;
    int max_health;
    int attack;
} Player;

void player_init(Player* player);
void player_move(Player* player, int dx, int dy);

#endif // PLAYER_H
