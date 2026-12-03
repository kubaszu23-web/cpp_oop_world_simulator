#include "fox.h"
#include <iostream>
#include "world.h"
#define LEFT 0
#define UP 1
#define RIGHT 2
#define DOWN 3
Fox::Fox(int x, int y, World *w)
    : Animal(3, 7, x, y, 0, w) {}

void Fox::draw()
{
    std::cout << "F";
}
void Fox::action()
{
    int moved = 0;
    int move_direction;
    int newx = positionX, newy = positionY;
    int attempts = 0;
    // checking borders
    while (moved == 0 && (attempts < 100))
    {
        attempts++;
        move_direction = rand() % 4;
        if (move_direction == LEFT && positionX != 0 && (this->world->getOrganismFromXY(positionX - 1, positionY) == nullptr || this->world->getOrganismFromXY(positionX - 1, positionY)->get_strength() <= strength))
        {
            newx -= 1;
            moved = 1;
        }
        else if (move_direction == UP && positionY != 0 && (this->world->getOrganismFromXY(positionX, positionY - 1) == nullptr || this->world->getOrganismFromXY(positionX, positionY - 1)->get_strength() <= strength))
        {
            newy -= 1;
            moved = 1;
        }
        else if (move_direction == RIGHT && positionX != this->world->getWidth() - 1 && (this->world->getOrganismFromXY(positionX + 1, positionY) == nullptr || this->world->getOrganismFromXY(positionX + 1, positionY)->get_strength() <= strength))
        {
            newx += 1;
            moved = 1;
        }
        else if (move_direction == DOWN && positionY != this->world->getHeight() - 1 && (this->world->getOrganismFromXY(positionX, positionY + 1) == nullptr || this->world->getOrganismFromXY(positionX, positionY + 1)->get_strength() <= strength))
        {
            newy += 1;
            moved = 1;
        }
    }
    // no colision
    if (moved == 1)
    {
        if (this->world->getOrganismFromXY(newx, newy) == nullptr)
        {
            this->world->setOrganism(nullptr, this->positionX, this->positionY);
            this->positionX = newx;
            this->positionY = newy;
            this->world->setOrganism(this, newx, newy);
        }
        else
         collision(this->world->getOrganismFromXY(newx, newy));
    }
}