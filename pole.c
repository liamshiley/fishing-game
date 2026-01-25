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
        default: 
            printf("Invalid pole");
            Pole null_pole = {0};
            return null_pole;
    }
}