#ifndef GAMESTATE_H
#define GAMESTATE_H
#include <stdbool.h>
#include "inventory.h"
#include "pole.h"
typedef struct{
    Inventory inventory;
    float money;
    int current_location_id;
    Pole current_pole;
}GameState;

bool save_game(GameState* state);
bool load_game(GameState* state);
void init_game_state();


#endif