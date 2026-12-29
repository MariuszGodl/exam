#include "Belladonna.h"

Belladonna::Belladonna(World &world, const Position &position, const int & strength)
        : Plant(world, position, BELLADONNA_SYMBOL,BELLADONNA_STRENGTH)
{
    toxic = true;
}
Organism *Belladonna::getBaby(const Position &position) {
    Organism * seed = new Belladonna(this->world, position);
    return seed;
}

std::string Belladonna::getName() {
    return "Belladonna";
}

Belladonna::~Belladonna() = default;
