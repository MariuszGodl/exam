#include "God.h"
#include "Organism.h"

God::God() = default;
void God::announceBirth(Organism *dad, Organism *mum, Organism *baby) {
    std::string announcement = dad->getName() + " from position (" + std::to_string(dad->getPosition().y) + ", "+ std::to_string(dad->getPosition().x)
            + ") with "
            + mum->getName() + " from position (" + std::to_string(mum->getPosition().y) + ", " + std::to_string(mum->getPosition().x)
            + ") had a baby "
            + baby->getName() + " at position (" + std::to_string(baby->getPosition().y) + ", " + std::to_string(baby->getPosition().x)
            + ").";
    announcements.push_back(announcement);
}
void God::announceFight(Organism *aggressor, Organism *defender) {
    std::string announcement = aggressor->getName() + " from position (" + std::to_string(aggressor->getPosition().y) + ", "+ std::to_string(aggressor->getPosition().x)
                               + ") attacked "
                               + defender->getName() + " at position (" + std::to_string(defender->getPosition().y) + ", " + std::to_string(defender->getPosition().x)
                               + ").";
    announcements.push_back(announcement);
}
void God::announceSowing(Organism *sower, Organism *seedling) {
    std::string announcement = sower->getName() + " in position (" + std::to_string(sower->getPosition().y) + ", "+ std::to_string(sower->getPosition().x)
                               + ") spread "
                               + seedling->getName() + " at position (" + std::to_string(seedling->getPosition().y) + ", " + std::to_string(seedling->getPosition().x)
                               + ").";
    announcements.push_back(announcement);
}
void God::announceDeath(Organism *corpse) {
    std::string announcement = "Poor "
                               + corpse->getName() + " lies dead at position (" + std::to_string(corpse->getPosition().y) + ", " + std::to_string(corpse->getPosition().x)
                               + ").";
    announcements.push_back(announcement);
}
void God::announceConsummation(Organism *compost) {
    std::string announcement = compost->getName() + " was eaten at position (" + std::to_string(compost->getPosition().y) + ", " + std::to_string(compost->getPosition().x) + ").";
    announcements.push_back(announcement);
}
void God::announceFear(Organism *prey, Organism *hunter) {
    std::string announcement = prey->getName() + " at position (" + std::to_string(prey->getPosition().y) + ", " + std::to_string(prey->getPosition().x)
                               + ") hesitated from moving at position ("
                               + std::to_string(hunter->getPosition().y) + ", " + std::to_string(hunter->getPosition().x)
                               + ") occupied by " + hunter->getName() + ".";
    announcements.push_back(announcement);
}
void God::announceStay(Organism *flax) {
    std::string announcement = flax->getName() + " stayed at position (" + std::to_string(flax->getPosition().y) + ", " + std::to_string(flax->getPosition().x) + ").";
    announcements.push_back(announcement);
}
void God::announceDefence(Organism * aggressor, Organism * defender) {
    std::string announcement = defender->getName() + " defended at position (" + std::to_string(defender->getPosition().y) + ", " + std::to_string(defender->getPosition().x)
                               + ") from " + aggressor->getName() + " attacking at position ("
                               + std::to_string(aggressor->getPosition().y) + ", " + std::to_string(aggressor->getPosition().x)
                               + ").";
    announcements.push_back(announcement);
}
void God::announceEscape(Organism *refugee, const Position & safe_tile) {
    std::string announcement = refugee->getName() + " escaped from position ("
                               + std::to_string(refugee->getPosition().y) + ", " + std::to_string(refugee->getPosition().x)
                               + ") to position ("
                               + std::to_string(safe_tile.y) + ", " + std::to_string(safe_tile.x)
                               + ").";
    announcements.push_back(announcement);
}

void God::announcePoisoning(Organism *victim, Organism *poison) {
    std::string announcement = victim->getName() + " tried to eat " + poison->getName() + " at position ("
                               + std::to_string(poison->getPosition().y) + ", " + std::to_string(poison->getPosition().x)
                               + ") and died from poisoning.";
    announcements.push_back(announcement);
}
void God::announceIntoxication(Organism *victim, Organism *poison) {
    std::string announcement = poison->getName() + " from position (" + std::to_string(poison->getPosition().y) + ", "+ std::to_string(poison->getPosition().x)
                               + ") intoxicated "
                               + victim->getName() + " at position (" + std::to_string(victim->getPosition().y) + ", " + std::to_string(victim->getPosition().x)
                               + ").";
    announcements.push_back(announcement);
}
void God::announceAbility(Organism *hero) {
    std::string announcement = hero->getName() + " from position (" + std::to_string(hero->getPosition().y) + ", " + std::to_string(hero->getPosition().x)
                               + ") drunk his magic potion.";
    announcements.push_back(announcement);
}
std::vector<std::string> God::getAnnouncements() {
    return announcements;
}
void God::speak() {
    for (std::string & announcement : getAnnouncements())
    {
        std::cout << announcement << std::endl;
    }
    std::cout << std::endl << "What you will do next?" << std::endl;
    announcements.clear();
}
God::~God() = default;








