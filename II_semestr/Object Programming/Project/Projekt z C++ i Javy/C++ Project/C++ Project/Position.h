#ifndef CPROJECT_POSITION_H
#define CPROJECT_POSITION_H
#include <cstdlib>

#define NUMBER_OF_DIRECTION 4 //number of world directions

class Position {
public:
    enum {
        NORTH,
        EAST,
        SOUTH,
        WEST,
        STAY
    };
    int y;
    int x;
    static int getDirection();
};

#endif //CPROJECT_POSITION_H
