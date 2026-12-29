#define NEW_GAME	'n'
#define EXIT		'q'
#define LOAD		'o'
#define SAVE		's'
#define NEXT        'p'
#include "World.h"
#include <Windows.h>

class Menu {
private:
    World & world;
    bool exit;
public:
    explicit Menu(World &world);
    bool end() const;
    bool getInstruction();
    void setConsoleTitle();
    ~Menu();

};

