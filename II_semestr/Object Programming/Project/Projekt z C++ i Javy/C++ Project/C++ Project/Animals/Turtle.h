#pragma once
#include "../Animal.h"

#define TURTLE_CHANCE_TO_MOVE 25
#define TURTLE_SHIELD true

#define TURTLE_SYMBOL 'T'
#define TURTLE_STRENGTH 2
#define TURTLE_INITIATIVE 1

class Turtle : public Animal{
public:
    Turtle(World &world, const Position &position, const int & strength = TURTLE_STRENGTH);
    bool sameSpecies(Organism * org) override;
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    bool getShield(Organism * attacker) const override;
    void action() override;
    ~Turtle() override;
};
