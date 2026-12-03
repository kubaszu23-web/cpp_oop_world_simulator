#include <iostream>
#include "plant.h"
#include <cstdlib>
#include "world.h"
using namespace std;

#define LEFT 0
#define UP 1
#define RIGHT 2
#define DOWN 3

Plant::Plant(int s, int i, int x, int y, int a, World *w)
    : Organism(s, i, x, y, a, w)
{
}
bool Plant::isAnimal()
{
    return false;
}

void Plant::action()
{
    // 5% chance to sow
    if (rand() % 20 == 2)
    {
        bool foundSpot = false;
        int newX, newY;
        for (int dx = -1; dx <= 1 && !foundSpot; dx++)
        {
            for (int dy = -1; dy <= 1 && !foundSpot; dy++)
            {
                if (dx == 0 && dy == 0)
                    continue;
                int checkX = this->positionX + dx;
                int checkY = this->positionY + dy;

                if (this->world->isPositionValid(checkX, checkY))
                {
                    if (this->world->getOrganismFromXY(checkX, checkY) == nullptr)
                    {
                        newX = checkX;
                        newY = checkY;
                        foundSpot = true;
                    }
                }
            }
        }
        if (foundSpot)
        {
            this->world->setOrganism(this->getSpecies(), newX, newY);
            std::cout << "New " << this->getSpecies() << " sown at " << newX << "," << newY << endl;
        }
        else
        {
            std::cout << "No room to sow " << this->getSpecies() << "!" << endl;
        }
    }
}

void Plant::collision(Organism *other)
{
    int newx=this->positionX;
    int newy=this->positionY;
    cout << other->getSpecies() << " ate: " << this->getSpecies() << endl;
    this->world->setOrganism(nullptr,other->get_positionX(),other->get_positionY());
    this->world->removeOrganism(this);
    this->world->setOrganism(other,newx,newy);
    other->set_position(newx, newy);
}
