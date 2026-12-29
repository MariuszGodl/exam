#pragma once
#include "../Animal.h"

#define ANTELOPE_SYMBOL 'A'
#define ANTELOPE_STRENGTH 4
#define ANTELOPE_INITIATIVE 4

#define ANTELOPE_ESCAPE_CHANCE 50
#define ANTELOPE_STEPS 2

class Antelope : public Animal{
public:
    Antelope(World &world, const Position &position, const int & strength = ANTELOPE_STRENGTH);
    bool sameSpecies(Organism * org) override;
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Antelope() override;
};
