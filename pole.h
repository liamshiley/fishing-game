#ifndef POLE_H
#define POLE_H

typedef struct Pole {
    char name[32];
    int level;
} Pole;

Pole create_pole(int level);

#endif