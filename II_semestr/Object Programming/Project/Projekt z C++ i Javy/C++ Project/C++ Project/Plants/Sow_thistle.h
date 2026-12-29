#pragma once
#include "../Plant.h"

#define SOW_THISTLE_SOWING_TRIES 3
#define SOW_THISTLE_SYMBOL '@'

class Sow_thistle : public Plant {
public:
    Sow_thistle(World &world, const Position &position, const int & strength = PLANT_STRENGTH);
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Sow_thistle() override;
};
