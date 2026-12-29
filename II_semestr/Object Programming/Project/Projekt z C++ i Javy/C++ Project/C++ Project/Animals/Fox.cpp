#include "Fox.h"

Fox::Fox(World & world, const Position & position, const int & strength)
        : Animal(world, strength, FOX_INITIATIVE, position, FOX_SYMBOL)
{
}
bool Fox::sameSpecies(Organism *org) {
    return dynamic_cast<const Fox*>(org);
}
Organism * Fox::getBaby(const Position &position) {
    Organism * baby = new Fox(this->world, position);
    return baby;
}
bool Fox::collision(Organism *defender) {
    if (defender->getStrength() > this->getStrength())
    {
        world.God().announceFear(this, defender);
        return false;
    }
    return Animal::collision(defender);
}
std::string Fox::getName() {
    return "Fox";
}
Fox::~Fox()
= default;
