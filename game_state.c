#include "game_state.h"
#include "inventory.h"
#include "location.h"
#include "pole.h"
#include <stdbool.h>

#define LOCATION_AMOUNT 10
#define INVENTORY_SIZE 20

GameState init_game_state(){
    GameState newGameState;
    newGameState.current_location = get_location(1);
    newGameState.current_pole = create_pole(1);;
    newGameState.money = 0;
    newGameState.highestLocation  = 1;
    newGameState.unlocked_locations[0] = true;
    newGameState.inventory = init_inventory(20);
    return newGameState;
}