#include "Position.h"

int Position::getDirection() //get random direction
{
    int randNumber = rand();
    int dir = randNumber % NUMBER_OF_DIRECTION;
    if (dir == 0)
        return NORTH;
    else if (dir == 1)
        return WEST;
    else if (dir == 2)
        return SOUTH;
    else
        return EAST;
}