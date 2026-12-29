#include "Antelope.h"

Antelope::Antelope(World & world, const Position & position, const int & strength)
        : Animal(world, strength, ANTELOPE_INITIATIVE, position, ANTELOPE_SYMBOL)
{
    steps = ANTELOPE_STEPS;
    escape_chance = ANTELOPE_ESCAPE_CHANCE;
}
bool Antelope::sameSpecies(Organism *org) {
    return dynamic_cast<const Antelope*>(org);
}
Organism * Antelope::getBaby(const Position &position) {
    Organism * baby = new Antelope(this->world, position);
    return baby;
}
std::string Antelope::getName() {
    return "Antelope";
}
Antelope::~Antelope()
= default;
