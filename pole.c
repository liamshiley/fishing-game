#include "pole.h"

static const Pole poles[] = {
    {.name = "Starter Rod", .level = 1, .threshold = 1.0},
    {.name = "Wooden Rod", .level = 2, .threshold = 1.64},
    {.name = "Sturdy Rod", .level = 3, .threshold = 1.98},
    {.name = "Steel Rod", .level = 4, .threshold = 2.19},
    {.name = "Epic Rod", .level = 5, .threshold = 2.42}};

Pole create_pole(int level) {
    if (level < 1 || level > MAX_POLE_LEVEL) {
        return (Pole){0};
    }
    return poles[level - 1];
}