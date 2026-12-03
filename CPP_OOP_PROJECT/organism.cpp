#include "world.h"
#include <iostream>
using namespace std;
#include "organism.h"

Organism::Organism(int s, int i, int x, int y, int a, World *w)
    : strength(s), initiative(i), positionX(x), positionY(y), age(a), world(w)
{
}
int Organism::get_initiative() const
{
    return initiative;
}
int Organism::get_age() const
{
    return age;
}
int Organism::get_positionX() const
{
    return positionX;
}
int Organism::get_positionY() const
{
    return positionY;
}
int Organism::get_strength() const
{
    return strength;
}
void Organism::set_strength(int newStrength)
{
    this->strength = newStrength;
}
void Organism::set_position(int x, int y)
{
    this->positionX = x;
    this->positionY = y;
}
void Organism::increase_age()
{
    age++;
}
int Organism::get_lastTurnMultiplicaion(){
    return lastTurnMultiplicaion;
}
void Organism::set_lastTurnMultiplicaion(int i){
    this->lastTurnMultiplicaion=i;
}
bool Organism::isDead(){
    return this->isdead;
}
void Organism::isDead(bool b){
    this->isdead=b;
}
bool Organism::hasDeflectedAttack(Organism& attacker){
    return false;
}
