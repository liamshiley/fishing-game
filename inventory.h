#ifndef INVENTORY_H
#define INVENTORY_H
#include "fish.h"
#include <stdbool.h>

struct Inventory{
    int count;
    int maxCap;
    Fish* fish_array;
}typedef Inventory;

void init_inventory(Inventory*, int max_cap);
bool add_fish(Inventory*, Fish);
bool remove_fish(Inventory*, int index);
bool is_full(Inventory*);


#endif