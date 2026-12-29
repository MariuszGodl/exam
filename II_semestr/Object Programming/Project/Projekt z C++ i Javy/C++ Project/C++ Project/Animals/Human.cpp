#include "Human.h"
Human::Human(World &world, const Position &position, const int & strength ,const int & ability_work, const int & ability_cool_down)
        : Animal(world, strength, HUMAN_INITIATIVE, position, HUMAN_SYMBOL), ability_work(ability_work), ability_cool_down(ability_cool_down)
{
}
bool Human::sameSpecies(Organism *org) {
    return dynamic_cast<const Human*>(org);
}
int Human::getDirection() {
    int directions;
    std::vector<bool> windRose = { true, true, true, true, true};
    windRose = checkIfBorder(windRose);
    do {
        int key = _getwch();
        switch (key) {
            case KEY_PRESSED: {
                int key2 = _getwch();
                switch (key2) {
                    case KEY_UP: {
                        if (!windRose[Position::NORTH]) {
                            std::cout << "You arrived at north" << std::endl;
                            directions = Position::STAY;
                            std::cout << "Press any key to continue...";
                            _getch();
                        } else {
                            directions = Position::NORTH;
                        }
                        break;
                    }
                    case KEY_DOWN: {
                        if (!windRose[Position::SOUTH]) {
                            std::cout << "You arrived at south" << std::endl;
                            directions = Position::STAY;
                            std::cout << "Press any key to continue...";
                            _getch();
                        } else {
                            directions = Position::SOUTH;
                        }
                        break;
                    }
                    case KEY_RIGHT: {
                        if (!windRose[Position::EAST]) {
                            std::cout << "You arrived at east" << std::endl;
                            directions = Position::STAY;
                            std::cout << "Press any key to continue...";
                            _getch();
                        } else {
                            directions = Position::EAST;
                        }
                        break;
                    }
                    case KEY_LEFT: {
                        if (!windRose[Position::WEST]) {
                            std::cout << "You arrived at west" << std::endl;
                            directions = Position::STAY;
                            std::cout << "Press any key to continue...";
                            _getch();
                        } else {
                            directions = Position::WEST;
                        }
                        break;
                    }
                    default: {
                    }
                }
                break;
            }
            case SPECIAL_ABILITY: {
                this->specialAbility();
                directions = Position::STAY;
                break;
            }
            case PASS: {
                directions = Position::STAY;
                break;
            }
            default: {
            }
        }
    } while(!windRose[directions]);

    return directions;
}
Organism * Human::getBaby(const Position &position) {
    Organism * baby = new Human(this->world, position);
    return baby;
}
void Human::action() {
    Animal::action();
    this->abilityTime();
}
void Human::specialAbility() {
    if (ability_cool_down > 0 || ability_work > 0)
        //the ability is still working or it has cool down
    {
        return;
    }
    ability_cool_down = ABILITY_COOL_DOWN;
    ability_work = ABILITY_TIME + 1;
}
void Human::magical_potion() {
    if (ability_work == ABILITY_TIME + 1) {
        this->world.God().announceAbility(this);
        this->setStrength(MAGICAL_POTION_BUFF);
    }
    else if (ability_work > 0) {
        this->setStrength(this->getStrength() - 1);
        return;
    }
}
void Human::abilityTime() {
    if (ability_work > 0) {
        this->magical_potion();
        ability_work--;
    }
    else if (ability_cool_down > 0) {
        ability_cool_down--;
    }
}
std::string Human::getName() {
    return "Human";
}

std::string Human::save() const {
    std::string save;
    save += Organism::save();
    save += ' ';
    save += std::to_string(this->ability_work);
    save += ' ';
    save += std::to_string(this->ability_cool_down);
    return save;
}

Human::~Human()
= default;