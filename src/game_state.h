#ifndef GAMESTATE_H
#define GAMESTATE_H
#include "inventory.h"
#include "location.h"
#include "pole.h"
#include <stdbool.h>

typedef struct {
    Inventory inventory;
    float money;
    Location *current_location;
    bool unlocked_locations[LOCATION_AMOUNT];
    int highestLocation;
    Pole current_pole;
} GameState;

bool save_game(GameState *state);
bool load_game(GameState *state);
bool init_game_state(GameState *state);

#endif