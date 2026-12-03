#include <iostream>
#include <ctime>
#include <conio.h>
#include "world.h"
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_ABILITY 115
#define KEY_ESC 27
#define ARROWS 224
#define KEY_SAVE 118
#define KEY_LOAD 108


using namespace std;

int main()
{
    srand(time(NULL));
    World world(20, 20);
    world.setOrganism("Human", 10, 10);
    world.setOrganism("Antelope", 3, 3);
    world.setOrganism("Turtle", 3, 4);
    world.setOrganism("Wolf", 3, 5);
    world.setOrganism("Sheep", 15, 5);
    world.setOrganism("Fox", 1, 18);
    world.setOrganism("Wolf", 10, 2);
    world.setOrganism("Wolf", 5, 15);

    world.setOrganism("Grass", 0, 0);
    world.setOrganism("Grass", 10, 15);
    // world.setOrganism("Sow thistle", 19, 19);
    world.setOrganism("Guarana", 10, 5);
    world.setOrganism("Belladonna", 2, 10);
    world.setOrganism("Sosnowsky's hogweed", 15, 15);

    while (true)
    {

        cout << "Author[Jakub Szulc], Index: [208346]" << endl;
        cout << "Arrows: Movement | 's': Alzurs shield | ESC: exit" << endl;
        cout << "-----------------------------------------------------------" << endl;

        world.drawWorld();

        cout << "-----------------------------------------------------------" << endl;

        int key = _getch();
        if (key == ARROWS)
        {
            key = _getch();
            switch (key)
            {
            case KEY_UP:
                world.setHumanMove(1);
                break;
            case KEY_DOWN:
                world.setHumanMove(3);
                break;
            case KEY_LEFT:
                world.setHumanMove(0);
                break;
            case KEY_RIGHT:
                world.setHumanMove(2);
                break;
            }
        }
        else if (key == KEY_ABILITY)
        {
            world.setAbilityRequest(true);
        }
        else if (key == KEY_ESC)
        {
            break;
        }
        else if (key == KEY_SAVE)
        {
            world.saveState("savegame.txt");
            cout << "--- Game state saved ---" << endl;
        }
        else if (key == KEY_LOAD)
        {
            world.loadState("savegame.txt");
            cout << "--- Game state loaded ---" << endl;
        }
        else
        {
            continue;
        }
        world.makeTurn();
    }

    return 0;
}