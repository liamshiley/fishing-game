#ifndef SHOP_H
#define SHOP_H
#include "game_state.h"

float sell_fish(GameState *state, int index);
bool upgrade_pole(GameState *state);
bool upgrade_boat(GameState *state); // upgrade location;
float sell_all(GameState *state);
int get_upgrade_cost(GameState *state, int i);
#endif