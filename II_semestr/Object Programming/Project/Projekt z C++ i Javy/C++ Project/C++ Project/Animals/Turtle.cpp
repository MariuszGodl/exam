#include "Turtle.h"

Turtle::Turtle(World & world, const Position & position, const int & strength)
        : Animal(world, strength, TURTLE_INITIATIVE, position, TURTLE_SYMBOL)
{
    shield = TURTLE_SHIELD;
}
bool Turtle::sameSpecies(Organism *org) {
    return dynamic_cast<const Turtle*>(org);
}
Organism * Turtle::getBaby(const Position &position) {
    Organism * baby = new Turtle(this->world, position);
    return baby;
}
void Turtle::action() {
    int chance = rand() % 100;
    if (chance < TURTLE_CHANCE_TO_MOVE) //turtle possibility to stay
    {
        this->setAge(this->getAge() + 1); //become older
        world.God().announceStay(this);
        world.moveToQueue(this);
        return;
    }
    Animal::action();
}
bool Turtle::getShield(Organism *attacker) const {
    if (attacker->getStrength() < 5) //turtle possibility to defence
    {
        world.God().announceDefence(attacker, (Organism *) this);
        return true;
    }
    return false;
}
std::string Turtle::getName() {
    return "Turtle";
}
Turtle::~Turtle()
= default;
