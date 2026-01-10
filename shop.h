#ifndef SHOP_H
#define SHOP_H
#include "game_state.h"

void shop_menu(GameState* state);
bool sell_fish(GameState* state, int index);
#endif