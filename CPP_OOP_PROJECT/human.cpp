#include "human.h"
#include "world.h"
#include <iostream>
#define LEFT 0
#define UP 1
#define RIGHT 2
#define DOWN 3
#define ABILITYDURATION 5
Human::Human(int x, int y, World *w)
    : Animal(5, 4, x, y, 0, w), abilityDuration(0), abilityCooldown(0) {}
void Human::draw()
{
    std::cout << "H";
}
void Human::activateAbility(World* w)
{

    if (abilityCooldown == 0 && abilityDuration == 0)
    {
        abilityDuration = ABILITYDURATION;
        abilityCooldown = 2 * ABILITYDURATION;
        std::cout << "Alzur's Shield activated!" << std::endl;
    }
    else
    {
        std::cout << "Ability on cooldown or already active!" << std::endl;
    }
}
void Human::action()
{
    if (this->world->getAbilityRequest())
    {
        this->activateAbility(this->world);
        this->world->setAbilityRequest(false); 
    }
    if (abilityDuration > 0)
        abilityDuration--;
    if (abilityCooldown > 0)
        abilityCooldown--;
    int direction = this->world->getHumanMove();
    int newX = positionX;
    int newY = positionY;
    if (direction == LEFT)
        newX--;
    else if (direction == UP)
        newY--;
    else if (direction == RIGHT)
        newX++;
    else if (direction == DOWN)
        newY++;
    else
        return;
    if (this->world->isPositionValid(newX, newY))
    {
        Organism *target = this->world->getOrganismFromXY(newX, newY);
        if (target == nullptr)
        {
            this->world->setOrganism(nullptr, positionX, positionY);
            positionX = newX;
            positionY = newY;
            this->world->setOrganism(this, positionX, positionY);
        }
        else
        {
            collision(target);
        }
    }
}

bool Human::hasDeflectedAttack(Organism &attacker)
{
    if (this->abilityDuration > 0)
    {
        Point p = world->findRandomFreeNeighbor(this->positionX, this->positionY);
        if (p.x != -1)
        {
            std::cout << "Shield pushes " << attacker.getSpecies() << " to " << p.x << "," << p.y << endl;
            world->setOrganism(nullptr, attacker.get_positionX(), attacker.get_positionY());
            attacker.set_position(p.x, p.y);
            world->setOrganism(&attacker, p.x, p.y);
            return true;
        }
    }
    return false;
}
void Human::set_abilityCooldown(int ac){
    this->abilityCooldown=ac;
}
void Human::setAbilityDuration(int ad){
    this->abilityDuration=ad;
}
int Human::get_abilityCooldown(){
    return this->abilityCooldown;
}
int Human::getAbilityDuration(){
    return this->abilityDuration;
}