#include "shop.h"
#include "game_state.h"
#include "inventory.h"
#include "location.h"
#include "pole.h"
#include <stdbool.h>
#include <stdio.h>

int boat_upgrade_cost[] = {200, 600, 1500, 4000};
int pole_upgrade_cost[] = {50, 120, 300, 650};

int get_upgrade_cost(GameState *state, int i) {

    if (i == 0) {
        if (state->highestLocation == LOCATION_AMOUNT) {
            return 0;
        }
        return boat_upgrade_cost[state->highestLocation - 1];
    } else if (i == 1) {
        if (state->current_pole.level == MAX_POLE_LEVEL) {
            return 0;
        }
        return pole_upgrade_cost[state->current_pole.level - 1];
    } else {
        return 0;
    }
}

void add_money(GameState *state, float amount) { state->money += amount; }

void remove_money(GameState *state, float amount) { state->money -= amount; }

bool upgrade_boat(GameState *state) {
    if (state->highestLocation == LOCATION_AMOUNT) {
        printf("\tYoure at the hightst location level!\n");
        return false;
    }
    if (state->money < boat_upgrade_cost[state->highestLocation]) {
        printf("\n\tYou dont have the funds! Keep fishin pal!\n");
        return false;
    }
    remove_money(state, boat_upgrade_cost[state->highestLocation - 1]);
    state->highestLocation++;
    state->unlocked_locations[state->highestLocation - 1] = true;
    return true;
}

bool upgrade_pole(GameState *state) {
    if (state->current_pole.level == MAX_POLE_LEVEL) {
        printf("\tYoure at the hightst pole level!\n");
        return false;
    }
    if (state->money < pole_upgrade_cost[state->current_pole.level - 1]) {
        printf("\n\tYou dont have the funds! Keep fishin pal!\n");
        return false;
    }
    remove_money(state, pole_upgrade_cost[state->current_pole.level - 1]);
    state->current_pole = create_pole(state->current_pole.level + 1);
    printf("\n\tYou obtained the %s\n", state->current_pole.name);
    return true;
}

float sell_all(GameState *state) {
    if (state->inventory.count == 0) {
        return 0;
    }
    float total_price = 0.0;
    int count = state->inventory.count;
    for (int i = 0; i < count; i++) {
        total_price += sell_fish(state, 0);
    }
    save_game(state);
    return total_price;
}

float sell_fish(GameState *state, int index) {
    if (index > state->inventory.count) {
        // printf("No fish in slot: %d\n", index);
        return 0.0;
    }
    Fish fishToSell = state->inventory.fish_array[index];
    float price_of_fish = (1.0 + fishToSell.rarity * 1.2) * fishToSell.weight;
    remove_fish(&state->inventory, index);
    add_money(state, price_of_fish);
    return price_of_fish;
}