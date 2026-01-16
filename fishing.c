#include "fishing.h"
#include "fish.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


Fish generate_random_fish(Location *location){
    Fish newFish;
    int range = location->fish_count * 10;
    //Between 1 and fish_count
    int randNum = (rand() % range) + 1;
    //Weight will be randomly between 20 - 60
    int randWeight = (rand() % 21) + 20;
    switch (location->id) {
        //First location, Pond
        case 1:
            if(randNum <= 3){
            //Rarity = 3;
            newFish = location->available_fish[2];
            }else if (randNum <= 20){
            //Rarity = 1;
            newFish = location->available_fish[0];
            }else {
            //Rarity = 2;
            newFish = location->available_fish[1];
            }
            break;

        default:
            fprintf(stderr, "Invalid pond ID");
    }
    newFish.weight = randWeight;
    return newFish;
}

bool attempt_catch(Pole *pole, Fish *randFish){
    //TODO
    return false;
}