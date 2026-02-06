#ifndef FISHING_H
#define FISHING_H
#include "game_state.h"
#include "location.h"
#include "pole.h"
#include <stdbool.h>
#include <sys/time.h>

bool attempt_catch(Pole *pole, Fish *randFish);
Fish generate_random_fish(Location *location, GameState *state);
void get_adjusted_weights(Location *location, Pole *pole,
                          float *adjustedWeights);
#endif
