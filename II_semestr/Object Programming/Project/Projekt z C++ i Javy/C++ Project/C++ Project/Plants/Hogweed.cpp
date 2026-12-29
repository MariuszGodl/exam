#include "Hogweed.h"

Hogweed::Hogweed(World &world, const Position &position, const int & strength)
        : Plant(world, position, HOGWEED_SYMBOL, strength)
{
    toxic = true;
}
Organism *Hogweed::getBaby(const Position &position) {
    Organism * seed = new Hogweed(this->world, position);
    return seed;
}
void Hogweed::action() {
    Position start = this->getPosition();
    Position pos = start;
    std::vector<bool> to_kill (NUMBER_OF_DIRECTIONS, true);
    this->checkIfBorder(to_kill);
    for (int i = 0; i < NUMBER_OF_DIRECTIONS; i++)
    {
        if (to_kill[i])
        {
            pos = relocate(i, pos);
            if (this->world.getTail(pos) != nullptr)
            {
                Organism *victim = this->world.getTail(pos);
                if (isAnimal(victim))
                {
                    world.God().announceIntoxication(victim, this);
                    this->die(victim);
                }
            }
            pos = start;
        }
    }
    world.moveToQueue(this);
}
std::string Hogweed::getName() {
    return "Hogweed";
}
Hogweed::~Hogweed() = default;