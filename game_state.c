#include "game_state.h"
#include "fish.h"
#include "inventory.h"
#include "location.h"
#include "pole.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#define LOCATION_AMOUNT 10
#define INVENTORY_SIZE 20

bool init_game_state(GameState *state) {
    Location *loc = get_location(1);
    if (loc == NULL) {
        printf("Failed to read location");
        return false;
    }
    state->current_location = loc;
    state->current_pole = create_pole(1);
    state->money = 0;
    state->highestLocation = 1;
    state->unlocked_locations[0] = true;
    state->inventory = init_inventory(INVENTORY_SIZE);
    return true;
}

void parse_pole(char *line, GameState *state) {
    int index = 0;
    char buff[20];
    while (line[index] != '\n' && line[index] != '\0') {
        buff[index] = line[index];
        index++;
    }
    buff[index] = '\0';
    int poleLevel = atoi(buff);
    printf("\n%d\n", poleLevel);
    state->current_pole = create_pole(poleLevel);
}

void parse_money(char *line, GameState *state) {
    int index = 0;
    char buff[20];
    while (line[index] != '\n' && line[index] != '\0') {
        buff[index] = line[index];
        index++;
    }
    buff[index] = '\0';
    float money = atof(buff);
    state->money = money;
}

void parse_unlocked_locations(char *line, GameState *state) {
    int index = 0;
    char buff[20];
    int locationCount = 0;
    for (int q = 0; q < LOCATION_AMOUNT; q++) {
        int localIndex = 0;
        while (line[index] != ';' && line[index] != '\n') {
            buff[localIndex] = line[index];
            localIndex++;
            index++;
        }
        buff[localIndex] = '\0';
        if (buff[0] == 't') {
            state->unlocked_locations[q] = true;
            locationCount = q + 1;
        } else {
            state->unlocked_locations[q] = false;
        }
        if (line[index] != '\0') {
            index++;
        }
    }
    state->highestLocation = locationCount;
}

bool save_game(GameState *state) {
    // Clear file to overwrite it
    FILE *fp;
    char *fileName = "save.txt";
    fp = fopen(fileName, "w");
    if (fp == NULL) {
        printf("Error opening file");
        return false;
    }

    for (int i = 0; i < state->inventory.count; i++) {
        fprintf(fp, "%s %f %d\n", state->inventory.fish_array[i].type,
                state->inventory.fish_array[i].weight,
                state->inventory.fish_array[i].rarity);
    }
    fprintf(fp, "\n");

    // Location T/F
    for (int i = 0; i < LOCATION_AMOUNT; i++) {
        if (i > 0) {
            fprintf(fp, ";");
        }
        fprintf(fp, "%s", state->unlocked_locations[i] ? "ture" : "false");
    }
    fprintf(fp, "\n");
    fprintf(fp, "%f\n", state->money);
    fprintf(fp, "%d", state->current_pole.level);
    fclose(fp);
    return true;
}

bool load_game(GameState *state) {
    FILE *fp;
    fp = fopen("save.txt", "r");
    int lineSize = 100;
    char currentLine[lineSize];
    if (fp == NULL) {
        printf("Could not open/find file");
        return false;
    }
    state->inventory = init_inventory(INVENTORY_SIZE);
    bool inventoryInitialized = false;
    int loadState = 0;
    int i = 0;
    while (fgets(currentLine, lineSize, fp) != NULL) {
        if (strlen(currentLine) < 1 || currentLine[0] == '\n') {
            if (!inventoryInitialized) {
                inventoryInitialized = true;
                state->inventory.count = i;
                state->inventory.maxCap = INVENTORY_SIZE;
            }
            continue;
        }
        if (!inventoryInitialized) {
            int j = 0;
            char name[25];
            while (currentLine[j] != ' ' && currentLine[j] != '\0') {
                name[j] = currentLine[j];
                j++;
            };
            name[j] = '\0';
            j++;
            char weight[25];
            int k = 0;
            while (currentLine[j] != ' ' && currentLine[j] != '\0') {
                weight[k] = currentLine[j];
                k++;
                j++;
            }
            weight[k] = '\0';
            float weightF = atof(weight);
            j++;
            int p = 0;
            char rarity[5];
            while (currentLine[j] != '\n' && currentLine[j] != '\0') {
                rarity[p] = currentLine[j];
                p++;
                j++;
            }
            rarity[p] = '\0';
            int rarityI = atoi(rarity);
            Fish newFish = create_fish(name, weightF, rarityI);
            state->inventory.fish_array[i] = newFish;
            i++;
        } else {
            switch (loadState) {
            case 0:
                parse_unlocked_locations(currentLine, state);
                loadState++;
                break;
            case 1:
                parse_money(currentLine, state);
                loadState++;
                break;
            case 2:
                parse_pole(currentLine, state);
                loadState++;
                break;
            }
        }
    }
    fclose(fp);
    return true;
}
