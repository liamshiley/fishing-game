#include "location.h"
#include <stdnoreturn.h>
#include <string.h>

static Location locations[] = {
    // id=1: Starter Pond
    {.id = 1,
     .name = "Pond",
     .fish_count = 4,
     .available_fish = {{.type = "Bluegill", .weight = 0.5, .rarity = 1},
                        {.type = "Largemouth Bass", .weight = 3.5, .rarity = 1},
                        {.type = "Koi", .weight = 6.0, .rarity = 2},
                        {.type = "Mirror Carp", .weight = 35.0, .rarity = 3}},

     .spawn_weights = {48, 38, 12, 2}},

    {.id = 2,
     .name = "Sewer",
     .fish_count = 4,
     .available_fish = {{.type = "Catfish", .weight = 3.0, .rarity = 1},
                        {.type = "Eel", .weight = 2.0, .rarity = 2},
                        {.type = "Giant Catfish", .weight = 40.0, .rarity = 3},
                        {.type = "Alligator", .weight = 500.0, .rarity = 5}},
     .spawn_weights = {80, 40, 10, 1}},

    {.id = 3,
     .name = "River",
     .fish_count = 5,
     .available_fish = {{.type = "Trout", .weight = 1.0, .rarity = 1},
                        {.type = "Smallmouth Bass", .weight = 2.0, .rarity = 1},
                        {.type = "Walleye", .weight = 3.5, .rarity = 2},
                        {.type = "Sturgeon", .weight = 25.0, .rarity = 3},
                        {.type = "Bull Shark", .weight = 400.0, .rarity = 4}},
     .spawn_weights = {50, 50, 20, 10, 1}},

    {.id = 4,
     .name = "Lake",
     .fish_count = 6,
     .available_fish = {{.type = "Perch", .weight = 0.8, .rarity = 1},
                        {.type = "Bluegill", .weight = 0.5, .rarity = 1},
                        {.type = "Walleye", .weight = 3.5, .rarity = 2},
                        {.type = "Lake Trout", .weight = 10, .rarity = 3},
                        {.type = "Alligator Gar", .weight = 50.0, .rarity = 4},
                        {.type = "Greenland Shark",
                         .weight = 800.0,
                         .rarity = 5}},

     .spawn_weights = {50, 50, 40, 30, 5, 1}},

    {.id = 5,
     .name = "Waterfall",
     .fish_count = 7,
     .available_fish =
         {{.type = "Brook Trout", .weight = 0.8, .rarity = 1},
          {.type = "Rainbow Trout", .weight = 3.0, .rarity = 2},
          {.type = "Chinook Salmon", .weight = 10.0, .rarity = 2},
          {.type = "Bull Trout", .weight = 15.0, .rarity = 3},
          {.type = "Beluga Sturgeon", .weight = 100.0, .rarity = 4},
          {.type = "White Sturgeon", .weight = 200.0, .rarity = 5},
          {.type = "Oarfish", .weight = 400.0, .rarity = 6}},
     .spawn_weights = {40, 36, 20, 15, 6, 3, 1}},

};

Location *get_location(int id) {
    if (id < 1 || id > (int)(sizeof(locations) / sizeof(locations[0]))) {
        return NULL;
    }
    return &locations[id - 1];
}