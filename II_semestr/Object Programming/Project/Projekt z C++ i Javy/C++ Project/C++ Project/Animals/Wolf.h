#pragma once
#include "../Animal.h"

#define WOLF_SYMBOL 'W'
#define WOLF_STRENGTH 9
#define WOLF_INITIATIVE 5

class Wolf : public Animal{
public:
    Wolf(World &world, const Position &position, const int & strength = WOLF_STRENGTH);
    bool sameSpecies(Organism * org) override;
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Wolf() override;
};

