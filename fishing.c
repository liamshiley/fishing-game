#include "fishing.h"
#include "fish.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


Fish generate_random_fish(Location *location){
    Fish newFish;
    int range = location->fish_count * 10;
    //Between 1 and fish_count
    int randNum = (rand() % range) + 1;
    //Weight will be randomly between 20 - 60
    int randWeight = (rand() % 10) + 1;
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
    int randDec = (rand() % 100) + 1;
    newFish.weight *= randWeight + .01 * randDec;
    return newFish;
}

bool attempt_catch(Pole *pole, Fish *randFish){
    int randTime = (rand() % 10) + 3;
    printf("Casting line!\n");
    fflush(stdout);
    for(int i = 0; i < randTime; i++){
        sleep(1);
        printf(".");
        fflush(stdout);
    }

    printf("\n");
    printf("FISH ON THE LINE AFTER %d SECONDS\n", randTime);

    char c;
    struct timeval start, end;
    gettimeofday(&start, NULL);
    read(STDIN_FILENO, &c, 1);
    gettimeofday(&end, NULL);
    double seconds = (end.tv_sec - start.tv_sec) + 
    (end.tv_usec  - start.tv_usec) / 1000000.0;
    
    double threshold;
    if(pole->level == 1){
        threshold = 3.0;
    }else if (pole->level == 2) {
        threshold = 5.0;
    }
    if(seconds < threshold){
        printf("YOU CAUGHT A %s AND ITS %.2f LB'S\n", randFish->type, randFish->weight);
        return true;
    } else {
        printf("%s got away...", randFish->type);
        return  false;
    }

    return false;
}