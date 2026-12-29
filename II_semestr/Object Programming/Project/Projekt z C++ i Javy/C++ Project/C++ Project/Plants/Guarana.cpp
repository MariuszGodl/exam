#include "Guarana.h"

Guarana::Guarana(World &world, const Position &position, const int & strength)
        : Plant(world, position, GUARANA_SYMBOL)
{
    nutrient = true;
}
Organism *Guarana::getBaby(const Position &position) {
    Organism * seed = new Guarana(this->world, position);
    return seed;
}
std::string Guarana::getName() {
    return "Guarana";
}
Guarana::~Guarana() = default;
