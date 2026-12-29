#include "Organism_list.h"

int Organisms_list::getOrganism() //generate random organism
{
    int randNumber = rand();
    int organism = randNumber % NUMBER_OF_ORGANISMS;

    if (organism == 0)
        return WOLF;
    else if (organism == 1)
        return SHEEP;
    else if (organism == 2)
        return FOX;
    else if (organism == 3)
        return TURTLE;
    else if (organism == 4)
        return ANTELOPE;
    else if (organism == 5)
        return GRASS;
    else if (organism == 6)
        return GUARANA;
    else if (organism == 7)
        return SOW_THISTLE;
    else if (organism == 8)
        return BELLADONNA;
    else
        return HOGWEED;
}

