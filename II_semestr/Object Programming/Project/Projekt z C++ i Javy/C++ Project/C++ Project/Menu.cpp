#include "Menu.h"

Menu::Menu(World &world) : world(world) {
exit = false;
}
bool Menu::end() const {
    return exit;
}
void Menu::setConsoleTitle() {
    SetConsoleTitle("Oskar Koloszko s188941 - Meadow simulator");
}
bool Menu::getInstruction() {
    char instruction;
    this->setConsoleTitle();
    std::cin >> instruction;
    switch (instruction)
    {
        case NEW_GAME:
        {
            int width;
            int heigth;
            std::cout << "Enter dimensions of the board:" << std::endl;
            std::cin >> width >> heigth;
            world.createNewGame(width, heigth);
            return true;
        }
        case EXIT:
        {
            this->exit = true;
            std::cout << "Thanks for playing" << std::endl;
            std::cout << "Press any key to exit...";
            _getch();
            return true;
        }
        case LOAD:
        {
            std::string file_name;
            std::cout << "Enter the name of the file to load" << std::endl;
            std::cin >> file_name;
            this->world.load(file_name);
            std::cout << "You continue your game from:" << file_name << ".txt" << std::endl;
            std::cout << "Press any key to continue...";
            _getch();
            return true;
        }
        case SAVE:
        {
            std::string file_name;
            std::cout << "Enter the name of the file to save" << std::endl;
            std::cin >> file_name;
            this->world.save(file_name);
            std::cout << "You saved your game to: " << file_name << ".txt" << std::endl;
            std::cout << "Press any key to continue...";
            _getch();
            return true;
        }
        case NEXT:
        {
            return false;
        }
        default:
        {
            return true;
        }
    }
}

Menu::~Menu() = default;

