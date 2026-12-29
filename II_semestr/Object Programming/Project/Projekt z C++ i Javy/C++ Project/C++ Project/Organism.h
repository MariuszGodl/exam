#pragma once
#include "World.h"

#define NUTRICITY 3 //Strength added after eating a nutrient plant
#define NUMBER_OF_DIRECTIONS 4 //number of the world directions
class World;

class Organism {
protected:
    char symbol;
    bool alive = true;
    bool shield = false;
    bool nutrient = false;
    bool toxic = false;
    int age = 1;
    int escape_chance = 0;
    int strength;
    int initiative;
    Position position;
    World &world;
    virtual int getDirection();
    int getEmptyDirection();
public:
    Organism(World &world, int strength, const int & initiative, Position & position, const char & symbol);
    virtual Organism * getBaby(const Position & position) = 0;
    virtual bool collision(Organism * defender) = 0;
    virtual std::string getName() = 0;
    virtual void action() = 0;
    char getSymbol() const;
    int getStrength() const;
    int getInitiative() const;
    int getAge() const;
    int getEscapeChance() const;
    Position getPosition() const;
    void setPosition(const Position & position);
    void setAge(int age);
    void setStrength(int strength);
    void setInitiative(int initiative);
    bool isAlive() const;
    bool isNutrient() const;
    bool isToxic() const;
    static bool isPlant (Organism * org);
    static bool isAnimal (Organism * org);
    virtual bool getShield(Organism * attacker) const;
    std::vector<bool> & checkIfBorder (std::vector<bool> & windRose);
    std::vector<bool> & checkIfEmpty (std::vector<bool> & windRose);
    static Position relocate(const int & direction, Position &new_pos);
    Position newPosition();
    Position newEmptyPosition();
    void die(Organism * defender);
    void draw(const int & y, const int & x) const;
    virtual std::string save() const;
    virtual ~Organism();
};