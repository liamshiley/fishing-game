#include "shop.h"
#include "game_state.h"
#include "inventory.h"
#include "location.h"
#include "pole.h"

#include <stdbool.h>
#include <stdio.h>

int boat_upgrade_cost[] = {100, 300, 500, 5000};
int pole_upgrade_cost[] = {20, 30, 40, 60};


void add_money(GameState* state, float amount){
    state->money += amount;
}

void remove_money(GameState* state, float amount){
    state->money -= amount;
}

void shop_menu(GameState* state, int choice){
    switch (choice) {
        case 1:
            upgrade_boat(state);
            break;
        case 2:
            upgrade_pole(state);
            break;
        case 3:
            return;
        default:
            return;
    }
}

bool upgrade_boat(GameState* state){
    if (state->highestLocation == 5){
        printf("Youre at the hightst location level!\n");
        return false;
    } 
    if(state->money < boat_upgrade_cost[state->highestLocation]){
        printf("You dont have enough money!\n");
        return false;
    }
    remove_money(state, boat_upgrade_cost[state->highestLocation]);
    state->highestLocation++;
    state->unlocked_locations[state->highestLocation] = true;
    Location tempLocation = get_location(state->highestLocation);
    printf("Boat upgraded! You can now travel to %s\n", tempLocation.name);
    return true;
}

bool upgrade_pole(GameState *state){
    if (state->current_pole.level == 5){
        printf("Youre at the hightst pole level!\n");
        return false;
    }
    if(state->money < pole_upgrade_cost[state->current_pole.level]){
        printf("You dont have enough money!\n");
        return false;
    }
    remove_money(state, pole_upgrade_cost[state->current_pole.level]);
    state->current_pole = create_pole(state->current_pole.level + 1);
    printf("You obtained the %s\n", state->current_pole.name);
    return true;
}

bool sell_fish(GameState* state, int index){ 
    if(index >= state->inventory.count){
        printf("No fish in slot: %d\n", index);
        return  false;
    }
    Fish fishToSell = state->inventory.fish_array[index];
    float price_of_fish = (float)fishToSell.rarity * fishToSell.weight;
    remove_fish(&state->inventory, index);
    add_money(state, price_of_fish);
    return true;
}