#include "belladonna.h"
#include <iostream>
#include "world.h"
#define GUARANABONUS 3
Belladonna::Belladonna(int x, int y, World* w) 
    : Plant(99, 0, x, y, 0, w) {}

void Belladonna::draw() {
    std::cout << "b"; 
}
void Belladonna::collision(Organism *other)
{
    cout << other->getSpecies() << " ate: " << this->getSpecies() << " and died!" << endl;
    this->world->setOrganism(nullptr,other->get_positionX(),other->get_positionY());
    this->world->removeOrganism(other);
}