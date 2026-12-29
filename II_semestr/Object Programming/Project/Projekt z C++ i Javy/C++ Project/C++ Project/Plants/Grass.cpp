#include "Grass.h"

Grass::Grass(World &world, const Position &position, const int & strength)
        : Plant(world, position, GRASS_SYMBOL)
{
}
Organism *Grass::
getBaby(const Position &position) {
    Organism * seed = new Grass(this->world, position);
    return seed;
}
std::string Grass::getName() {
    return "Grass";
}
Grass::~Grass() = default;




