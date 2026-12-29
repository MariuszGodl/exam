#include "Sow_thistle.h"

Sow_thistle::Sow_thistle(World &world, const Position &position, const int & strength)
        : Plant(world, position, SOW_THISTLE_SYMBOL)
{
    sowing = SOW_THISTLE_SOWING_TRIES;
}
Organism *Sow_thistle::getBaby(const Position &position) {
    Organism * seed = new Sow_thistle(this->world, position);
    return seed;
}
std::string Sow_thistle::getName() {
    return "Sow_thistle";
}
Sow_thistle::~Sow_thistle() = default;