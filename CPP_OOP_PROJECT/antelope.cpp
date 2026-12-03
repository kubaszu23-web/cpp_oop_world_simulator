#include "antelope.h"
#include <iostream>
#include "world.h"
#define LEFT 0
#define UP 1
#define RIGHT 2
#define DOWN 3
Antelope::Antelope(int x, int y, World *w)
    : Animal(4, 4, x, y, 0, w) {}

void Antelope::draw()
{
    std::cout << "A";
}
void Antelope::action() 
{
    int moved = 0;
    int move_direction;
    int newx = positionX, newy = positionY;
    // checking borders
    while (moved == 0)
    {
        move_direction = rand() % 4;
        if (move_direction == LEFT && (positionX != 1&& positionX != 0))
        {
            newx -= 2;
            moved = 1;
        }
        else if (move_direction == UP && positionY != 1 && positionY != 0)
        {
            newy -= 2;
            moved = 1;
        }
        else if (move_direction == RIGHT && (positionX != this->world->getWidth() - 2 && positionX != this->world->getWidth() - 1))
        {
            newx += 2;
            moved = 1;
        }
        else if (move_direction == DOWN && (positionY != this->world->getHeight() - 2 && positionY != this->world->getHeight()-1))
        {
            newy += 2;
            moved = 1;
        }
    }
    // no colision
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
void Antelope::collision(Organism *other)
{
    if ((other->getSpecies() == this->getSpecies()) && (this->lastTurnMultiplicaion == 0) && (other->get_lastTurnMultiplicaion() == 0))
    {
        this->lastTurnMultiplicaion = 1;
        other->set_lastTurnMultiplicaion(1);
        bool foundSpot = false;
        int babyX, babyY;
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
                        babyX = checkX;
                        babyY = checkY;
                        foundSpot = true;
                    }
                }
            }
        }
        if (foundSpot)
        {
            this->world->setOrganism(this->getSpecies(), babyX, babyY);
            cout << "New " << this->getSpecies() << " born at " << babyX << "," << babyY << endl;
        }
        else
        {
            cout << "No room for a baby " << this->getSpecies() << "!" << endl;
        }
    }
    else if (other->getSpecies() != this->getSpecies())
    {
        
        if (other->hasDeflectedAttack(*this))
            return;
        if (!other->isAnimal())
            {
                other->collision(this);
                return;
            }
        cout << this->getSpecies() << " attack " << other->getSpecies() << endl;
        if (this->strength >= other->get_strength())
        {
            int deadx = other->get_positionX();
            int deady = other->get_positionY();
            this->world->removeOrganism(other);
            this->world->setOrganism(nullptr, this->positionX, this->positionY);
            this->world->setOrganism(this, deadx, deady);
            this->positionX = deadx;
            this->positionY = deady;
            cout << this->getSpecies() << " won!" << endl;
        }
        else if (this->strength < other->get_strength())
        {
            int deadx = this->positionX;
            int deady = this->positionY;
            this->world->removeOrganism(this);
            this->world->setOrganism(nullptr, this->positionX, this->positionY);
            cout << other->getSpecies() << " won!" << endl;
        }
    }
}
bool Antelope::hasDeflectedAttack(Organism& attacker){
    if (rand() % 2 == 1)
        {
            cout << "Atelope escaped fight" << endl;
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
                this->world->setOrganism(nullptr, this->positionX, this->positionY);
                this->world->setOrganism(this, newX, newY);
                this->positionX = newX;
                this->positionY = newY;
            }
            return true;
        }
        return false;
}