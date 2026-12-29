#include "Sheep.h"

Sheep::Sheep(World & world, const Position & position, const int & strength)
        : Animal(world, strength, SHEEP_INITIATIVE, position, SHEEP_SYMBOL)
{
}
bool Sheep::sameSpecies(Organism *org) {
    return dynamic_cast<const Sheep*>(org);
}
Organism * Sheep::getBaby(const Position &position) {
    Organism * baby = new Sheep(this->world, position);
    return baby;
}
std::string Sheep::getName() {
    return "Sheep";
}
Sheep::~Sheep()
= default;
