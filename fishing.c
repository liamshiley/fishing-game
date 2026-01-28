#include "fishing.h"
#include "fish.h"
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <unistd.h>

#define tc_clear_screen()                                                      \
    puts("\x1B[2J");                                                           \
    printf("\033[%d;%dH", 0, 0);

Fish generate_random_fish(Location *location) {
    Fish newFish;
    int range = location->fish_count * 10;
    // Between 1 and fish_count
    int randNum = (rand() % range) + 1;
    // Weight will be randomly between 20 - 60
    int randWeight = (rand() % 10) + 1;
    switch (location->id) {
    // First location, Pond
    case 1:
        if (randNum <= 1) {
            // Rarity = 3;
            newFish = location->available_fish[2];
            newFish.fishId = 3;
        } else if (randNum <= 20) {
            // Rarity = 1;
            newFish = location->available_fish[0];
            newFish.fishId = 1;
        } else {
            // Rarity = 2;
            newFish = location->available_fish[1];
            newFish.fishId = 2;
        }
        break;
    default:
        fprintf(stderr, "Invalid pond ID");
    }
    int randDec = (rand() % 100) + 1;
    newFish.weight *= randWeight + .01 * randDec;
    return newFish;
}

bool attempt_catch(Pole *pole, Fish *randFish) {
    int randTime = (rand() % 10) + 3;
    printf("Casting line!\n");
    fflush(stdout);
    sleep(1);
    tc_clear_screen() char c;
    int i = 0;
    bool inputDetected = false;
    while (i < randTime && !inputDetected) {
        printf(".");
        fflush(stdout);
        fd_set readFileDes;
        struct timeval timeout;

        FD_ZERO(&readFileDes);
        FD_SET(STDIN_FILENO, &readFileDes);

        timeout.tv_sec = 1;
        timeout.tv_usec = 0;
        int ret = select(1, &readFileDes, NULL, NULL, &timeout);
        if (ret > 0) {
            read(STDIN_FILENO, &c, 1);
            inputDetected = true;
        }
        i++;
    }
    if (inputDetected) {
        printf("You reeled in too early\n");
        return false;
    }
    tc_clear_screen();
    printf("FISH ON THE LINE AFTER %d SECONDS\n", randTime);
    double threshold;
    if (pole->level == 1) {
        threshold = 1.0;
    } else if (pole->level == 2) {
        threshold = 2.0;
    }

    fd_set readFileDes;
    struct timeval timeout;

    FD_ZERO(&readFileDes);
    FD_SET(STDIN_FILENO, &readFileDes);

    timeout.tv_sec = (int)threshold;
    timeout.tv_usec = 0;
    int ret = select(1, &readFileDes, NULL, NULL, &timeout);
    tc_clear_screen();
    int len = strlen(randFish->type);
    char *fishNameLower = malloc(len + 1);
    char *fishNameUpper = malloc(len + 1);
    for (int i = 0; i < len; i++) {
        fishNameUpper[i] = toupper(randFish->type[i]);
        fishNameLower[i] = tolower(randFish->type[i]);
    }
    fishNameUpper[len] = '\0';
    fishNameLower[len] = '\0';
    if (0 < ret) {
        read(STDIN_FILENO, &c, 1);
        printf("YOU CAUGHT A %s AND ITS %.2f LB'S\n", fishNameUpper,
               randFish->weight);
        return true;
    } else {
        printf("A %s got away...\n", fishNameLower);
        return false;
    }

    return false;
}