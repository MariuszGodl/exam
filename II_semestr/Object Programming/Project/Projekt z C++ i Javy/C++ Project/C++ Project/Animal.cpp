#include "Animal.h"

Animal::Animal(World &world, int strength, const int & initiative, Position position, const char & symbol)
        : Organism(world, strength, initiative, position, symbol)
{
}
std::vector<Position> Animal::findBabyHome(Organism * love) //finding a tail neighbouring parents for their baby
{
    std::vector<Position> tiles;
    if(this->getPosition().y - love->getPosition().y == 0) // checking position for kid if parents are on the same y-axis
    {
        tiles.push_back({this->getPosition().y - 1, this->getPosition().x});
        tiles.push_back({love->getPosition().y - 1, love->getPosition().x});
        tiles.push_back({this->getPosition().y + 1, this->getPosition().x});
        tiles.push_back({love->getPosition().y + 1, love->getPosition().x});
    }
    else if(this->getPosition().x - love->getPosition().x == 0) // checking position for kid if parents are on the same x-axis
    {
        tiles.push_back({this->getPosition().y, this->getPosition().x - 1});
        tiles.push_back({love->getPosition().y, love->getPosition().x - 1});
        tiles.push_back({this->getPosition().y, this->getPosition().x + 1});
        tiles.push_back({love->getPosition().y, love->getPosition().x + 1});
    }
    if((this->getPosition().y == 0 && love->getPosition().y == 0) || // checking extreme board positions
        (this->getPosition().x == 0 && love->getPosition().x == 0))
    {
        tiles.erase(tiles.begin());
        tiles.erase(tiles.begin());
    }
    else if((this->getPosition().y == world.getHeigth() - 1 && love->getPosition().y == world.getHeigth() - 1) ||
    (this->getPosition().x == world.getWidth() - 1 && love->getPosition().x == world.getWidth() - 1))
    {
        tiles.erase(tiles.begin() + 2);
        tiles.erase(tiles.begin() + 2);
    }
    return tiles;
}
void Animal::action()
{
    bool tired = false;
    this->setAge(this->getAge() + 1); //become older
    for (int step = 0; step < this->getSteps(); step++)
    {
        if (this->isAlive() && !tired)
        {
            Position position_to_check = this->newPosition();
            //if bred or collided, become tired and stop moving
            tired = tryMove(position_to_check);
        }
        else {
            break;
        }
    }
}

bool Animal::tryMove(const Position & finishing_pos)
{
    Position starting_pos = this->getPosition();
    Organism * org = world.getTail(finishing_pos);
    world.moveToQueue(this); //add to queue of organism that moved in this round
    if (finishing_pos.x == starting_pos.x && finishing_pos.y == starting_pos.y) //if did not move
    {
        return false;
    }
    if(this->sameSpecies(org)) //if encountered his soulmate
    {
        this->breed(org);
        return true;
    }
    else if (org == nullptr) //if the tile is empty
    {
        this->setPosition(finishing_pos);
        world.move(starting_pos, finishing_pos);
        return false;
    }
    else if (this->collision(org)) //in case of fight
    {
        this->setPosition(finishing_pos);
        world.move(starting_pos, finishing_pos);
        return true;
    }
    else
    {
        return true;
    }
}
bool Animal::escapeProtocol(Organism *defender, Organism *attacker)
{
    int chance_to_escape = rand() % 100;
    bool escaped = false;
    Position start = attacker->getPosition();
    Position escape_tile{};
    if (chance_to_escape < defender->getEscapeChance() || chance_to_escape < attacker->getEscapeChance())
    {
        escape_tile = getEscapeTile(defender);
        escaped = !(escape_tile.y == -1 || escape_tile.x == -1); //if there are no free tiles to escape
    }
    if (chance_to_escape < defender->getEscapeChance() && escaped)
    {
        attacker->setPosition(defender->getPosition());
        escape(defender, escape_tile); //defender escapes
        world.move(start, attacker->getPosition()); //attacker moves at his place
    }
    if (chance_to_escape < attacker->getEscapeChance() && escaped)
    {
        escape(attacker, escape_tile); //attacker escapes
    }
    return escaped;
}
Position Animal::getEscapeTile(Organism * refugee)
{
    Position escape_tile = refugee->newEmptyPosition();
    if (escape_tile.x == -1 || escape_tile.y == -1) {
        return {-1, -1};
    }
    return escape_tile;
}
void Animal::escape(Organism *refugee, const Position & escape_tile)
{
    world.God().announceEscape(refugee, escape_tile);
    world.move(refugee->getPosition(), escape_tile);
    refugee->setPosition(escape_tile);
}
bool Animal::collision(Organism * defender)
{
    world.God().announceFight(this, defender);
    bool escaped = escapeProtocol(defender, this); //check if the attacker or defender escaped
    if (!defender->getShield(this) && !escaped)
        //if defender has not a shield and both attacker and defender are still in the war theatre
    {
        if (isPlant(defender))
        {
            world.God().announceConsummation(defender);
            if (defender->isNutrient()) //add strength after consumption
            {
                this->setStrength(this->getStrength() + NUTRICITY);
            }
            if (defender->isToxic()) //kill after consumption
            {
                world.God().announcePoisoning(this, defender);
                this->die(this);
                return false;
            }
            this->die(defender); //kill plant
            return true;
        }
        else if (this->getStrength() >= defender->getStrength())
        {
            world.God().announceDeath(defender);
            this->die(defender);
            return true;
        }
        else if (this->getStrength() < defender->getStrength())
        {
            world.God().announceDeath(this);
            this->die(this);
            return false;
        }
    }
    return false;
}
void Animal::breed(Organism *love)
{
    int index;
    std::vector<Position> possibleTiles = findBabyHome(love);
    if (possibleTiles.empty()) //if there are no tiles for baby
    {
        return;
    }
    do
    {
        index = std::rand() % possibleTiles.size(); //produce a random tile from possible ones
        if (this->world.getTail(possibleTiles[index]) == nullptr)
        {
            Organism * baby = this->getBaby(possibleTiles[index]);
            this->world.addRandomOrganism(possibleTiles[index], baby);
            world.God().announceBirth(this, love, baby);
            break;
        }
    } while(this->world.getTail(possibleTiles[index]) == nullptr);
}
int Animal::getSteps() const // return how many moves the animal have
{
    return steps;
}
Animal::~Animal() = default;


