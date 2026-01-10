#ifndef FISH_H

#define FISH_H

struct Fish{
    char type[32];
    float weight;
    int rarity;
}typedef Fish;

Fish create_fish(const char* type, float weight, int rarity);
float calculate_price(Fish* fish);

#endif