#ifndef INVENTORY_H
#define INVENTORY_H
#include "fish.h"
#include <stdbool.h>

struct Inventory{
    int count;
    int maxCap;
    Fish fish_array[10];
}typedef Inventory;

bool add_fish(Inventory*, Fish);
bool remove_fish(Inventory*, int index);
bool is_full(Inventory*);


#endif