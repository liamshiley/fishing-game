
#ifndef LOCATION_H
#define LOCATION_H
#include "fish.h"
#include <stdbool.h>

#define MAX_FISH_PER_LOCATION 10
#define LOCATION_AMOUNT 5
typedef struct Location {
    char name[32];
    Fish available_fish[MAX_FISH_PER_LOCATION];
    int spawn_weights[MAX_FISH_PER_LOCATION];
    int fish_count;
    int id;
} Location;

Location *get_location(int id);

#endif