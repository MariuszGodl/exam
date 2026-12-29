#pragma once
#include<iostream>
#include "Organism.h"

class Animal : public Organism {
protected:
    int steps = 1;
    virtual bool sameSpecies(Organism * org) = 0;
    std::vector<Position> findBabyHome(Organism * love);
    void breed(Organism * love);
    bool tryMove(const Position & pos);
    bool escapeProtocol(Organism * defender, Organism * attacker);

public:
    Animal(World &world, int strength, const int & initiative, Position position, const char & symbol);
    void action() override;
    static Position getEscapeTile(Organism * refugee);
    void escape(Organism * refugee, const Position & escape_tile);
    int getSteps() const;
    bool collision(Organism * defender) override;
    ~Animal() override;
};

