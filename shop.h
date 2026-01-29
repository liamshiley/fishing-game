#ifndef SHOP_H
#define SHOP_H
#include "game_state.h"

bool sell_fish(GameState *state, int index);
bool upgrade_pole(GameState *state);
bool upgrade_boat(GameState *state); // upgrade location;

#endif