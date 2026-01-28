#include "fish.h"
#include <string.h>

Fish create_fish(const char *type, float weight, int rarity) {
    Fish newFish;
    strcpy(newFish.type, type);
    newFish.rarity = rarity;
    newFish.weight = weight;
    return newFish;
}

float calculate_price(Fish *fish) {
    float price = 10.0;
    return price * fish->weight * fish->rarity;
}