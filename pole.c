#include "pole.h"
#include <string.h>

Pole create_starting_pole(){
    Pole newPole;
    strcpy(newPole.name, "Starter Rod");
    newPole.level = 1;
    return newPole;
}