#ifndef INVENTORY_H
#define INVENTORY_H
#include "fish.h"
#include <stdbool.h>

typedef struct Inventory {
    int count;
    int maxCap;
    Fish *fish_array;
} Inventory;

void free_inventory(Inventory *inventory);
Inventory init_inventory(int max_cap);
bool add_fish(Inventory *, Fish *fish);
bool remove_fish(Inventory *, int index);
bool is_full(Inventory *);

#endif