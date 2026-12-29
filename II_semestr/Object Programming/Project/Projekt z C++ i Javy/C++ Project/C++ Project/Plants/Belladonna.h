#pragma once
#include "../Plant.h"

#define BELLADONNA_SYMBOL 'B'
#define BELLADONNA_STRENGTH 99

class Belladonna : public Plant {
public:
    Belladonna(World &world, const Position &position, const int & strength = BELLADONNA_STRENGTH);
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    ~Belladonna() override;
};
