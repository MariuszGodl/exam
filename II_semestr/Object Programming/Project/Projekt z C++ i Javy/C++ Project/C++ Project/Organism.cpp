#include "Organism.h"
#include "Plant.h"
#include "Animal.h"

Organism::Organism(World &world, int strength, const int & initiative, Position &position, const char &symbol)
: world(world), strength(strength), initiative(initiative), position(position), symbol(symbol)
{
}
char Organism::getSymbol() const {
    return symbol;
}
int Organism::getStrength() const {
    return strength;
}
int Organism::getInitiative() const {
    return initiative;
}
int Organism::getAge() const {
    return age;
}
bool Organism::getShield(Organism * attacker) const {
    return shield;
}
int Organism::getEscapeChance() const {
    return escape_chance;
}
bool Organism::isAlive() const {
    return alive;
}
Position Organism::getPosition() const {
    return position;
}
void Organism::setStrength(int strength){
    this->strength = strength;
}
void Organism::setInitiative(int initiative) {
    this->initiative = initiative;
}
void Organism::setPosition(const Position & position) {
    this->position = position;
}
void Organism::setAge(int age) {
    this->age = age;
}
void Organism::die(Organism * defender) {
    defender->alive = false;
    world.kill(defender);
}
void Organism::draw(const int & y, const int & x) const {
    std::cout << symbol;
}
bool Organism::isPlant(Organism *org) {
    return dynamic_cast<const Plant*>(org);
}
bool Organism::isAnimal(Organism *org) {
    return dynamic_cast<const Animal*>(org);
}
bool Organism::isToxic() const {
    return toxic;
}
bool Organism::isNutrient() const {
    return nutrient;
}
int Organism::getDirection() //get random direction
{
    int directions;
    std::vector<bool> windRose = { true, true, true, true};
    windRose = checkIfBorder(windRose);
    do {
        directions = Position::getDirection();
    } while(!windRose[directions]);
    return directions;
}
int Organism::getEmptyDirection() //get random direction of an empty tile
{
    int directions;
    std::vector<bool> windRose = { true, true, true, true};
    windRose = checkIfBorder(windRose);
    windRose = checkIfEmpty(windRose);
    if (!windRose[Position::NORTH] && !windRose[Position::SOUTH] &&
    !windRose[Position::WEST] && !windRose[Position::EAST])
    {
        return -1;
    }
    do {
        directions = Position::getDirection();
    } while(!windRose[directions]);
    return directions;
}
Position Organism::newPosition() //get new random position
{
    int direction = this->getDirection();
    Position new_pos = this->getPosition();
    return relocate(direction, new_pos);
}
Position Organism::newEmptyPosition() // get new random empty position
{
    int direction = this->getEmptyDirection();
    Position new_pos = this->getPosition();
    return relocate(direction, new_pos);
}
Position Organism::relocate(const int & direction, Position &new_pos)
{
    if (direction == Position::NORTH) {
        new_pos.y -= 1;
    }
    else if (direction == Position::EAST) {
        new_pos.x += 1;
    }
    else if (direction == Position::SOUTH) {
        new_pos.y += 1;
    }
    else if (direction == Position::WEST) {
        new_pos.x -= 1;
    }
    else if (direction == Position::STAY) {
    }
    else {
        new_pos.x = -1;
        new_pos.y = -1;
    }
    return new_pos;
}
std::vector<bool> & Organism::checkIfBorder (std::vector<bool> & windRose) //check if current position is touching the border of the board
{
    Position pos = this->getPosition();
    if (pos.y == 0) {
        windRose[Position::NORTH] = false;
    }
    if (pos.y == world.getHeigth() - 1) {
        windRose[Position::SOUTH] = false;
    }
    if (pos.x == 0) {
        windRose[Position::WEST] = false;
    }
    if (pos.x == world.getWidth() - 1) {
        windRose[Position::EAST] = false;
    }
    return windRose;
}
std::vector<bool> & Organism::checkIfEmpty (std::vector<bool> & windRose) //check if the surrounding places are empty
{
    Position pos = this->getPosition();
    if (windRose[Position::NORTH] && world.getTail({pos.y - 1, pos.x}) != nullptr) {
        windRose[Position::NORTH] = false;
    }
    if (windRose[Position::SOUTH] && world.getTail({pos.y + 1, pos.x}) != nullptr) {
        windRose[Position::SOUTH] = false;
    }
    if (windRose[Position::WEST] && world.getTail({pos.y, pos.x - 1}) != nullptr) {
        windRose[Position::WEST] = false;
    }
    if (windRose[Position::EAST] && world.getTail({pos.y, pos.x + 1}) != nullptr) {
        windRose[Position::EAST] = false;
    }
    return windRose;
}

std::string Organism::save() const {
    std::string save;
    save += this->getSymbol();
    save += ' ';
    save += std::to_string(this->getAge());
    save += ' ';
    save += std::to_string(this->getPosition().x);
    save += ' ';
    save += std::to_string(this->getPosition().y);
    save += ' ';
    save += std::to_string(this->getStrength());
    return save;
}

Organism::~Organism()
= default;
