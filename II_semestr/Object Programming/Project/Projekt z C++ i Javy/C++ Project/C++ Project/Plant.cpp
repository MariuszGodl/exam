#include "Plant.h"

Plant::Plant(World &world, Position position, const char & symbol, const int & strength, double sowing_probability)
        : Organism(world, strength, PLANT_INITIATIVE, position, symbol), sowing_probability(sowing_probability)
{
}
double Plant::getSowingProbability() const {
    return sowing_probability;
}
void Plant::action() {
    if (this->isAlive())
    {
        for (int saw = 0; saw < this->getSowing(); saw++)
        {
            Position position_to_check = this->newEmptyPosition();
            if (position_to_check.x == -1 || position_to_check.y == -1)
                //there is no empty position to sow
            {
                return;
            }
            int chance = rand() % 100;
            if (chance < this->getSowingProbability())
            {
                trySow(position_to_check);
            }
            world.moveToQueue(this);
        }
    }
}
void Plant::trySow(const Position & pos) {
    Organism * seedling = this->getBaby(pos);
    this->world.addRandomOrganism(pos, seedling);
    world.God().announceSowing(this, seedling);
}
bool Plant::collision(Organism *defender) {
    Organism::die(defender);
    return true;
}
int Plant::getSowing() const {
    return sowing;
}
Plant::~Plant()
= default;




