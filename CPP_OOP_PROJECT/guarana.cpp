#include "guarana.h"
#include <iostream>
#include "world.h"
#define GUARANABONUS 3
Guarana::Guarana(int x, int y, World* w) 
    : Plant(0, 0, x, y, 0, w) {}

void Guarana::draw() {
    std::cout << "g"; 
}
void Guarana::collision(Organism *other)
{
    other->set_strength(other->get_strength() + GUARANABONUS);
    int newx=this->positionX;
    int newy=this->positionY;
    cout << other->getSpecies() << " ate: " << this->getSpecies() << endl;
    this->world->setOrganism(nullptr,other->get_positionX(),other->get_positionY());
    this->world->removeOrganism(this);
    this->world->setOrganism(other,newx,newy);
    other->set_position(newx, newy);
}