#include "Wolf.h"

Wolf::Wolf(World &world, const Position &position, const int & strength)
: Animal(world, strength, WOLF_INITIATIVE, position,WOLF_SYMBOL)
{
}
bool Wolf::sameSpecies(Organism *org) {
    return dynamic_cast<const Wolf*>(org);
}
Organism * Wolf::getBaby(const Position &position) {
    Organism * baby = new Wolf(this->world, position);
    return baby;
}
std::string Wolf::getName() {
    return "Wolf";
}
Wolf::~Wolf()
= default;
