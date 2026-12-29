#include "World.h"
#include "Menu.h"
#include<cstdlib>
#include<ctime>

int main() {
    int width, height;
    std::srand(std::time(nullptr));
    std::cout << "Enter the dimensions of the board" << std::endl;
    std::cin >> width >> height;
    World world(width, height);
    Menu menu (world);
    while(!menu.end())
    {
        system("cls");
        world.drawWorld();
        world.God().speak();
        if (menu.getInstruction())
        {
            continue;
        }
        world.makeTurn();
    }
    return 0;
}
