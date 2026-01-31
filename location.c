#include "location.h"
#include <stdnoreturn.h>
#include <string.h>

static Location locations[] = {
    // id=1: Starter Pond
    {.id = 1,
     .name = "Pond",
     .fish_count = 3,
     .available_fish = {{.type = "Bass", .weight = 3.0, .rarity = 1},
                        {.type = "Trout", .weight = 2.0, .rarity = 2},
                        {.type = "Catfish", 7.0, .rarity = 3}},
     .spawn_weights = {20, 79, 1}}};

Location *get_location(int id) {
    if (id < 1 || id > (int)(sizeof(locations) / sizeof(locations[0]))) {
        return NULL;
    }
    return &locations[id - 1];
}