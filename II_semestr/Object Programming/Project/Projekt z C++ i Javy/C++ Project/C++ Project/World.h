#pragma once
#include<vector>
#include<queue>
#include<cmath>
#include<string>
#include<fstream>
#include<iomanip>
#include<conio.h>
#include "God.h"
#include "Position.h"
#include "Organism_list.h"

class Organism;

#define POPULATION 0.1 //percent of density of population
class World {
private:
    God god;
    int width, heigth;
    int turn{};
    std::vector<std::vector<Organism*>> map;
    std::vector<Organism*> moveQueue;
    std::vector<Organism*> bornQueue;
    std::vector<Organism*> dieQueue;
    std::vector<Organism*> turnQueue;
    Organism * generateRandomOrganism(const Position & position);
    Organism * loadOrganism(std::ifstream & file);
    void createWorld(const int & width, const int & heigth,  const bool & loading = false, const double & percentOccupied = POPULATION, const int & turn = 0);
    void createOrganism(const double & percentOccupied);
    void createNewTurn();
    static bool compareInitiative(Organism * first,  Organism * second);
    void sortOrganisms();
    void printMenu();


public:
    World(const int & width,const int & height, const int & turn = 0, const double & percentOccupied = POPULATION);
    void createNewGame(const int & width, const int & heigth, const bool & loading = false, const int & turn = 0, const double & percentOccupied = POPULATION);
    God & God();
    int getHeigth() const;
    int getWidth() const;
    void addRandomOrganism(const Position & position, Organism * organism);
    Organism * getTail(const Position & pos);
    void drawWorld();
    void makeTurn();
    void move(const Position &from, const Position &to);
    void moveToQueue(Organism * toMove);
    void kill(Organism * corpse);
    void save(const std::string & name);
    void load(const std::string & name);

    ~World();


};

