#include "location.h"
#include "fish.h"
#include <stdnoreturn.h>
#include <string.h>
#include <stdio.h>


Location create_starter_pond(){
    Location newLocation;
    newLocation.fish_count = 3;
    newLocation.id = 1;
    strcpy(newLocation.name, "Pond");
    newLocation.available_fish[0] = create_fish("Bass", 3.0, 1);
    newLocation.available_fish[1] = create_fish("Trout", 2.0, 2);
    newLocation.available_fish[2] = create_fish("Catfish", 7.0, 3);
    return newLocation;
}

Location get_location(int id){
    switch (id) {
        case 1: return create_starter_pond();
        case 2: 
        case 3: 
        case 4:
        case 5:
        default:
            fprintf(stderr, "Invalid location Id");
            Location null_loc = {0};
            return null_loc;
    }

}