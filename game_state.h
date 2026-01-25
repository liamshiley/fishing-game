#ifndef GAMESTATE_H
#define GAMESTATE_H
#include <stdbool.h>
#include "inventory.h"
#include "location.h"
#include "pole.h"
typedef struct{
    Inventory inventory;
    float money;
    Location current_location;
    bool unlocked_locations[10];
    int highestLocation;
    Pole current_pole;
}GameState;

bool save_game(GameState* state);
bool load_game(GameState* state);
GameState init_game_state();


#endif