#pragma once
#include<iostream>
#include "Organism.h"

#define NORMAL_SOWING_PROBABILITY 10 //In percents
#define PLANT_INITIATIVE 0
#define PLANT_STRENGTH 0

class Plant : public Organism {
private:
    double sowing_probability;

protected:
    int sowing = 1;
    double getSowingProbability() const;
    void trySow(const Position & pos);

public:
    Plant(World &world, Position position, const char & symbol, const int & strength = PLANT_STRENGTH, double sowing_probability = NORMAL_SOWING_PROBABILITY);
    void action() override;
    int getSowing() const;
    bool collision(Organism * defender) override;
    ~Plant() override;
};

