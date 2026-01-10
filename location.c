#include "location.h"
#include "fish.h"
#include <string.h>


Location create_starter_pond(){
    Location newLocation;
    newLocation.fish_count = 3;
    strcpy(newLocation.name, "Pond");
    
    newLocation.available_fish[0] = create_fish("Bass", 3.0, 1);
    newLocation.available_fish[1] = create_fish("Bass", 2.0, 2);
    newLocation.available_fish[2] = create_fish("Bass", 7.0, 3);
    return newLocation;
}

Location get_location(int id){
    switch (id) {
        case 0: return create_starter_pond();
        default: return  create_starter_pond();
    }
}