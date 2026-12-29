#pragma once
#include "../Plant.h"

#define GUARANA_SYMBOL 'G'

class Guarana : public Plant {
public:
    Guarana(World &world, const Position &position, const int & strength = PLANT_STRENGTH);
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Guarana() override;
};
