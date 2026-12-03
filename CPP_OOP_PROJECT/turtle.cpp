#include "turtle.h"
#include <iostream>
#include "world.h"
#define LEFT 0
#define UP 1
#define RIGHT 2
#define DOWN 3
Turtle::Turtle(int x, int y, World *w)
    : Animal(2, 1, x, y, 0, w) {}

void Turtle::draw()
{
    std::cout << "T";
}
void Turtle::action(World &w)
{
    int moved = 0;
    int move_direction;
    int newx = positionX, newy = positionY;
    // checking borders
    if (rand() % 4 == 2)
    {
        while (moved == 0)
        {
            move_direction = rand() % 4;
            if (move_direction == LEFT && positionX != 0)
            {
                newx -= 1;
                moved = 1;
            }
            else if (move_direction == UP && positionY != 0)
            {
                newy -= 1;
                moved = 1;
            }
            else if (move_direction == RIGHT && positionX != w.getWidth() - 1)
            {
                newx += 1;
                moved = 1;
            }
            else if (move_direction == DOWN && positionY != w.getHeight() - 1)
            {
                newy += 1;
                moved = 1;
            }
        }
        // no colision
        if (w.getOrganismFromXY(newx, newy) == nullptr)
        {
            w.setOrganism(nullptr, this->positionX, this->positionY);
            this->positionX = newx;
            this->positionY = newy;
            w.setOrganism(this, newx, newy);
        }
        else
            collision(w.getOrganismFromXY(newx, newy));
    }
}
bool Turtle::hasDeflectedAttack(Organism &attacker)
{
    if (attacker.get_strength() < 5)
    {
        cout << this->getSpecies() << " deflected attack from: " << attacker.getSpecies() << endl;
        return true;
    }
    else
        return false;
}