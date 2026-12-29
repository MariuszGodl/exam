#include "World.h"
#include "AllOrganismsHeaders.h"

World::World(const int & width,const int & heigth, const int & turn, const double & percentOccupied)
{
    this->width = width;
    this->heigth = heigth;
    this->createWorld(width, heigth, false, percentOccupied);
}
God &World::God() {
    return this->god;
}
void World::makeTurn()
{
    for (Organism*& organism : turnQueue) {
        //for every organism in turn queue that is not on the death queue make a move
        if (std::find(dieQueue.begin(), dieQueue.end(), organism) != dieQueue.end())
        {
            continue;
        }
        organism->action();
    }
    this->createNewTurn();
    ++turn;
}
void World::printMenu()
{
    std::cout << "You are on turn number: " << this->turn <<  "." << std::endl <<  "Remember you always have those options to do: "  << std::endl;
    std::cout << std::setw(15) <<  "q - quit game" <<
              std::setw(23) << "n - set new game" <<
              std::setw(20) << "s - save game" <<
              std::setw(25) << "o - open game file" <<
              std::setw(26) << "p - enter next turn" << std::endl << std::endl;
    std::cout << "If you will hit next turn, remember to check your position at the board (hope you're not dead) and choose what to do:" << std::endl;
    std::cout << std::setw(15) << "arrows - move" <<
              std::setw(35) << "r - activate special ability" <<
              std::setw(35) << "p - stay at current position" << std::endl;
}
void World::drawWorld()
{
    this->printMenu();
    for (int w = 0; w < width + 2; w++)
    {
        std::cout << '-';
    }
    std::cout << std::endl;
    for (int y = 0; y < heigth; ++y) {
        std::cout << '|';
        for (int x = 0; x < width; ++x) {
            if (map[y][x] == nullptr) {
                std::cout << " ";
            }
            else {
                map[y][x]->draw(y, x);
            }
        }
        std::cout << '|' << std::endl;
    }
    for (int w = 0; w < width + 2; ++w)
    {
        std::cout << '-';
    }
    std::cout << std::endl;
}
void World::createNewGame(const int &width, const int &heigth, const bool & loading, const int & turn, const double &percentOccupied) //clear all the queues
{
    this->turnQueue.clear();
    this->moveQueue.clear();
    this->bornQueue.clear();
    this->dieQueue.clear();
    this->map.clear();
    createWorld(width, heigth, loading, percentOccupied, turn);
}
void World::createWorld(const int & width, const int & heigth, const bool & loading,
                        const double & percentOccupied, const int & turn)
{
    this->width = width;
    this->heigth = heigth;
    this->turn = turn;
    for (int y = 0; y < heigth; y++) {
        map.emplace_back();
        for (int x = 0; x < width; x++) {
            map[y].push_back(nullptr);
        }
    }
    if (loading) {
        return;
    }
    createOrganism(percentOccupied);
}

void World::moveToQueue(Organism * toMove)
{
    moveQueue.push_back(toMove);
}

void World::createOrganism(const double &percentOccupied)
{
    Position position = {std::rand() % heigth,std::rand() % width};
    int number_of_organism = 1;
    addRandomOrganism(position, new Human(*this, position)); //create human
    double population = floor(heigth * width * percentOccupied);
    while(number_of_organism < population)
    {
        //get random position and if the tile is empty put it in the world
        position = {std::rand() % heigth,std::rand() % width};
        if (map[position.y][position.x] == nullptr)
        {
            addRandomOrganism(position, nullptr);
        }
        number_of_organism++;
    }
}

void World::addRandomOrganism(const Position & position, Organism *organism)
{
    Organism * org = organism;
    if (org == nullptr)
    {
        org = generateRandomOrganism(position);
    }
    map[position.y][position.x] = org;
    bornQueue.push_back(org);
}

Organism * World::generateRandomOrganism(const Position & position)
{
    Organism * organism;
    int random_organism = Organisms_list::getOrganism();
    switch (random_organism)
    {
        case Organisms_list::WOLF:
            organism = new Wolf(*this, position);
            break;
        case Organisms_list::SHEEP:
            organism = new Sheep(*this, position);
            break;
        case Organisms_list::FOX:
            organism = new Fox(*this, position);
            break;
        case Organisms_list::TURTLE:
            organism = new Turtle(*this, position);
            break;
        case Organisms_list::ANTELOPE:
            organism = new Antelope(*this, position);
            break;
        case Organisms_list::GRASS:
            organism = new Grass(*this, position);
            break;
        case Organisms_list::GUARANA:
            organism = new Guarana(*this, position);
            break;
        case Organisms_list::SOW_THISTLE:
            organism = new Sow_thistle(*this, position);
            break;
        case Organisms_list::BELLADONNA:
            organism = new Belladonna(*this, position);
            break;
        case Organisms_list::HOGWEED:
            organism = new Hogweed(*this, position);
            break;
        default:
            return nullptr;
    }
    return organism;
}

int World::getHeigth() const
{
    return heigth;
}
int World::getWidth() const
{
    return width;
}

Organism *World::getTail(const Position &pos)
{
    return map[pos.y][pos.x];
}

void World::createNewTurn()
{
    turnQueue = moveQueue;
    turnQueue.insert(turnQueue.end(), bornQueue.begin(), bornQueue.end());
    turnQueue.erase(unique(turnQueue.begin(), turnQueue.end()), turnQueue.end());
    this->sortOrganisms();
    moveQueue.clear();
    bornQueue.clear();
    dieQueue.clear();
}
void World::sortOrganisms()
{
    stable_sort(turnQueue.begin(), turnQueue.end(), compareInitiative);
}
bool World::compareInitiative(Organism *first, Organism *second)
{
    if (first->getInitiative() > second->getInitiative() ||
    (first->getInitiative() == second->getInitiative() && first->getAge() > second->getAge()))
        //compare first initiative and in case of a draw compare age
    {
        return true;
    }
    else
    {
        return false;
    }
}
void World::move(const Position &from, const Position &to)
{
    std::swap(map[from.y][from.x], map[to.y][to.x]);
}
void World::kill(Organism *corpse)
{
    Position position = corpse->getPosition();
    dieQueue.push_back(corpse);
    map[position.y][position.x] = nullptr;
}

void World::save(const std::string &name) {
    std::ofstream file(name + ".txt");
    if(!file.good()) {
        std::cout << "ERROR CANNOT OPEN FILE" << std::endl;
        return;
    }
    file << turn << " " << width << " " << heigth << '\n';
    for (Organism*& organism : turnQueue) {
        if (std::find(dieQueue.begin(), dieQueue.end(), organism) != dieQueue.end() || !organism->isAlive()) {
            continue;
        }
        file << organism->save();
        file << '\n';
    }
    file.close();
    std::cout << "Game saved" << std::endl;
}

void World::load(const std::string &name) {
    std::ifstream file(name + ".txt");
    if(!file.good()) {
        std::cout << "ERROR CANNOT OPEN FILE" << std::endl;
        return;
    }
    int width, heigth, turn;
    Organism * organism;
    file >> turn >> width >> heigth;
    this->createNewGame(width, heigth, true, turn);
    while (file.peek() != EOF)
    {
        organism = this->loadOrganism(file);
        if(organism != nullptr)
        {
            this->addRandomOrganism(organism->getPosition(), organism);
        }
    }
    this->createNewTurn();
    std::cout << "Game loaded" << std::endl;
}

Organism *World::loadOrganism(std::ifstream & file) {
    char symbol;
    int age, x, y, strength, ability_time, ability_cool_down;
    file >> symbol >> age >> x >> y >> strength;
    Position position = {y, x};
    switch(symbol) {
        case HUMAN_SYMBOL: {
            file >> ability_time >> ability_cool_down;
            return new Human(*this, position, strength, ability_time, ability_cool_down);
        }
        case WOLF_SYMBOL:
            return new Wolf(*this, position, strength);
        case SHEEP_SYMBOL:
            return new Sheep(*this, position, strength);
        case FOX_SYMBOL:
            return new Fox(*this, position, strength);
        case TURTLE_SYMBOL:
            return new Turtle(*this, position, strength);
        case ANTELOPE_SYMBOL:
            return new Antelope(*this, position, strength);
        case GRASS_SYMBOL:
            return new Grass(*this, position, strength);
        case GUARANA_SYMBOL:
            return new Guarana(*this, position, strength);
        case SOW_THISTLE_SYMBOL:
            return new Sow_thistle(*this, position, strength);
        case BELLADONNA_SYMBOL:
            return new Belladonna(*this, position, strength);
        case HOGWEED_SYMBOL:
            return new Hogweed(*this, position, strength);
        default:
            return nullptr;
    }
}
World::~World()
= default;








