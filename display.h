#ifndef DISPLAY_H
#define DISPLAY_H
#include "fish.h"
#include "game_state.h"
#include "location.h"
void print_fish_rarities(Location *location, Pole *pole);
void print_inventory(GameState *state);
void print_shop(GameState *state);
void print_fish(Fish *fish);
void print_cast();
void print_main_menu();
void print_start_menu();
void print_location_list(GameState *state);
#endif