#include "pole.h"
#include <stdio.h>
#include <string.h>

Pole create_pole(int level){
    Pole newPole;
    switch (level) {
        case 1:
            strcpy(newPole.name, "Starter Rod");
            newPole.level = 1;
            return newPole;
        case 2:
            strcpy(newPole.name, "Wooden Rod");
            newPole.level = 2;
            return newPole;
        case 3:
            strcpy(newPole.name, "Metal Rod");
            newPole.level = 3;
            return newPole;
        case 4:
            strcpy(newPole.name, "Epic Rod");
            newPole.level = 4;
            return newPole;
        case 5: 
            strcpy(newPole.name, "Godly Rod");
            newPole.level = 5;
            return newPole;
        default: 
            printf("Invalid pole");
            Pole null_pole = {0};
            return null_pole;
    }
}