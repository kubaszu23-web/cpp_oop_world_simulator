#include "sosnowskys_hogweed.h"
#include <iostream>
#include "world.h"

Sosnowskys_hogweed::Sosnowskys_hogweed(int x, int y, World *w)
    : Plant(10, 0, x, y, 0, w) {}

void Sosnowskys_hogweed::draw()
{
    std::cout << "#";
}
void Sosnowskys_hogweed::action()
{
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            if (dx == 0 && dy == 0)
                continue;
            int checkX = this->positionX + dx;
            int checkY = this->positionY + dy;
            if (this->world->isPositionValid(checkX, checkY))
            {
                Organism *neighbor = this->world->getOrganismFromXY(checkX, checkY);
                if (neighbor != nullptr && neighbor->isAnimal())
                {
                    std::cout << getSpecies() << " kills " << neighbor->getSpecies() << "!" << std::endl;
                    this->world->removeOrganism(neighbor);
                }
            }
        }
    }
}
void Sosnowskys_hogweed::collision(Organism *other)
{
    std::cout << other->getSpecies() << " died trying to eat " << getSpecies() << "!" << std::endl;
    this->world->setOrganism(nullptr, other->get_positionX(), other->get_positionY());
    this->world->removeOrganism(other);
}