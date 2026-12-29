#pragma once
#include "../Animal.h"

#define FOX_SYMBOL 'F'
#define FOX_STRENGTH 3
#define FOX_INITIATIVE 7

class Fox : public Animal{

public:
    Fox(World &world, const Position &position, const int & strength = FOX_STRENGTH);
    bool sameSpecies(Organism * org) override;
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    bool collision(Organism * defender) override;
    ~Fox() override;
};
