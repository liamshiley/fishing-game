#ifndef FISHING_H
#define FISHING_H
#include <stdbool.h>
#include "location.h"
#include <sys/time.h>
#include "pole.h"

bool attempt_catch(Pole* pole, Fish* randFish);
Fish generate_random_fish(Location* location);

#endif
