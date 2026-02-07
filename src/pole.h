#ifndef POLE_H
#define POLE_H
#define MAX_POLE_LEVEL 5
typedef struct Pole {
    char name[32];
    int level;
    float threshold;
} Pole;

Pole create_pole(int level);

#endif