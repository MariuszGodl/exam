#pragma once
#include "../Plant.h"

#define GRASS_SYMBOL '/'

class Grass : public Plant {
public:
    Grass(World &world, const Position &position, const int & strength = PLANT_STRENGTH);
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Grass() override;
};

