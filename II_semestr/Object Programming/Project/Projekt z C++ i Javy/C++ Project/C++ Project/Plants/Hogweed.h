#pragma once
#include "../Plant.h"

#define HOGWEED_SYMBOL 'H'
#define HOGWEED_STRENGTH 10

class Hogweed : public Plant {
public:
    Hogweed(World &world, const Position &position, const int & strength = HOGWEED_STRENGTH);
    Organism * getBaby(const Position &position) override;
    std::string getName() override;
    void action() override;
    ~Hogweed() override;
};
