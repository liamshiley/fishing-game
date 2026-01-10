#ifndef POLE_H
#define POLE_H

struct Pole{
    char name[32];
    int level;
}typedef Pole;

Pole create_starting_pole();

#endif