
#ifndef LOCATION_H
#define LOCATION_H
#include "fish.h"
#include <stdbool.h>

typedef struct Location {
    char name[32];
    Fish available_fish[3];
    int fish_count;
    int id;
} Location;

Location *get_location(int id);
Location create_starter_pond();

#endif