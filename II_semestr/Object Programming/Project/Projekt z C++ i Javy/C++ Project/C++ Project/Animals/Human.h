#pragma once
#include "../Animal.h"
#include<conio.h>
#include<cwchar>
#define KEY_PRESSED 224
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_RIGHT 77
#define KEY_LEFT 75
#define SPECIAL_ABILITY 'r'
#define PASS 'p'

#define HUMAN_SYMBOL '$'
#define HUMAN_STRENGTH 5
#define HUMAN_INITIATIVE 4

#define ABILITY_TIME 5 //duration of special ability in turns
#define ABILITY_COOL_DOWN 5 //duration of cool down of special ability in turns

#define MAGICAL_POTION_BUFF 10 //strength gain after drinking the magical potion

class Human : public Animal {
private:
    int ability_work, ability_cool_down;
    void specialAbility();
    void magical_potion();
    void abilityTime();

public:
    Human(World &world, const Position &position, const int & strength = HUMAN_STRENGTH, const int & ability_work = 0, const int & ability_cool_down = 0);
    bool sameSpecies(Organism * org) override;
    Organism * getBaby(const Position &position) override;
    int getDirection() override;
    std::string getName() override;
    void action() override;
    std::string save() const override;
    ~Human() override;
};

