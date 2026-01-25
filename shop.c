#include "shop.h"
#include "game_state.h"
#include "location.h"

#include <stdbool.h>
#include <stdio.h>

int boatUpgradeCost[] = {100, 300, 500, 5000};
int poleUpgradeCost[] = {20, 30, 40, 60};

void shop_menu(GameState* state, int choice){
    switch (choice) {
        case 1:
            upgrade_boat(state);
            break;
        case 2:
            upgrade_pole(state);
        case 3:
            return;
        default:
            return;
    }
}

bool upgrade_boat(GameState* state){
    if (state->highestLocation == 5){
        printf("Youre at the hightst location level!");
        return false;
    } 
    if(state->money < boatUpgradeCost[state->highestLocation]){
        printf("You dont have enough money!");
        return false;
    }
    state->money -= boatUpgradeCost[state->highestLocation];
    state->highestLocation++;
    state->unlocked_locations[state->highestLocation] = true;
    Location tempLocation = get_location(state->highestLocation);
    printf("Boat upgraded! You can now travel to %s", tempLocation.name);
    return true;
}