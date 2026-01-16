
#ifndef LOCATION_H
#define LOCATION_H
#include "fish.h"
#include <stdbool.h>

struct Location{
    char name[32];
    Fish available_fish[3];
    int fish_count;
    int id;
}typedef Location;

Location get_location(int id);
Location create_starter_pond();


#endif