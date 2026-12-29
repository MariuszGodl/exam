#pragma once
#include<string>
#include<vector>
#include<iostream>
#include "Position.h"

class Organism;

class God {
private:
    std::vector<std::string> announcements;

public:
    God();
    ~God();
    std::vector<std::string> getAnnouncements();
    void announceBirth(Organism * dad, Organism * mum, Organism * baby);
    void announceFight(Organism * aggressor, Organism * defender);
    void announceSowing(Organism * sower, Organism * seedling);
    void announceDeath(Organism * corpse);
    void announceConsummation(Organism * compost);
    void announceFear(Organism * prey, Organism * hunter);
    void announceStay(Organism * flax);
    void announceDefence(Organism * aggressor, Organism * defender);
    void announceEscape(Organism * refugee, const Position & safe_tile);
    void announcePoisoning(Organism * victim, Organism * poison);
    void announceIntoxication(Organism * victim, Organism * toxic);
    void announceAbility(Organism *hero);
    void speak();
};


