#pragma once
#include "../Animal.h"

#define SHEEP_SYMBOL 'S'
#define SHEEP_STRENGTH 4
#define SHEEP_INITIATIVE 4

class Sheep : public Animal{
public:
    Sheep(World &world, const Position &position, const int & strength = SHEEP_STRENGTH);
    bool sameSpecies(Organism * org) override;
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Sheep() override;
};
