#include "fishing.h"
#include "display.h"
#include "fish.h"
#include "game_state.h"
#include "location.h"
#include <ctype.h>
#include <math.h>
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

void get_adjusted_weights(Location *location, Pole *pole,
                          float *adjustedWeights) {
    float poleBonus = 1.0 + (pole->level - 1) * .15f;

    for (int i = 0; i < location->fish_count; i++) {
        float multiplier = 1.0;
        if (location->available_fish[i].rarity >= 2)
            multiplier =
                powf(poleBonus, location->available_fish[i].rarity - 1);
        adjustedWeights[i] = (location->spawn_weights[i] * multiplier);
    }
}

Fish generate_random_fish(Location *location, GameState *state) {
    if (!location || location->fish_count == 0) {
        fprintf(stderr, "Invalid location\n");
        Fish empty = {0};
        return empty;
    }
    float adjustedWeights[location->fish_count];
    get_adjusted_weights(location, &state->current_pole, adjustedWeights);
    float total = 0.0;
    for (int i = 0; i < location->fish_count; i++) {
        total += adjustedWeights[i];
    }
    float roll = (float)rand() / RAND_MAX * total;
    float cumulative = 0.0;
    int index = 0;
    for (int i = 0; i < location->fish_count; i++) {
        cumulative += adjustedWeights[i];
        if (roll <= cumulative) {
            index = i;
            break;
        }
    }
    Fish newFish = location->available_fish[index];
    newFish.fishId = index + 1;
    //  Rand weight
    float min = .7;
    float variation = min + (rand() % 601) / 1000.0;
    newFish.weight *= variation;
    return newFish;
}

bool attempt_catch(Pole *pole, Fish *randFish) {
    int randTime = (rand() % 10) + 3;
    printf("Casting line!\n(Press anything to reel in)\n");
    print_cast();
    printf("----------------------------------------\n\n");
    fflush(stdout);
    sleep(1);
    char c;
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
        printf("\nYou reeled in too early\n");
        return false;
    }
    tc_clear_screen();
    printf("FISH ON THE LINE AFTER %d SECONDS\n", randTime);
    fflush(stdout);
    double threshold = pole->threshold;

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
        return true;
    } else {
        printf("A %s got away...\n", fishNameLower);
        return false;
    }

    return false;
}