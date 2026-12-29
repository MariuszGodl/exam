#include<cstdlib>

#define NUMBER_OF_ORGANISMS 10

class Organisms_list {
public:
    enum {
        WOLF,
        SHEEP,
        FOX,
        TURTLE,
        ANTELOPE,
        GRASS,
        GUARANA,
        SOW_THISTLE,
        BELLADONNA,
        HOGWEED
    } organism;
    static int getOrganism();
};
