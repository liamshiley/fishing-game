#include "inventory.h"
#include "fish.h"
#include <stdlib.h>
#include <string.h>

Inventory init_inventory(int max_cap) {
    Inventory inventory;
    inventory.count = 0;
    inventory.maxCap = max_cap;
    inventory.fish_array = malloc(sizeof(Fish) * max_cap);
    return inventory;
}
void free_inventory(Inventory *inventory) {
    free(inventory->fish_array);
    inventory->fish_array = NULL;
    inventory->count = 0;
}

bool is_full(Inventory *inventory) {
    if (inventory->count == inventory->maxCap) {
        return true;
    }
    return false;
}

bool add_fish(Inventory *inventory, Fish *fish) {
    if (is_full(inventory))
        return false;
    inventory->fish_array[inventory->count] = *fish;
    inventory->count++;
    return true;
}
bool remove_fish(Inventory *inventory, int index) {
    if (index < 0 || index >= inventory->count)
        return false;
    for (int i = index; i < inventory->count - 1; i++) {
        inventory->fish_array[i] = inventory->fish_array[i + 1];
    }
    inventory->count--;
    memset(&inventory->fish_array[inventory->count], 0, sizeof(Fish));
    return true;
}
