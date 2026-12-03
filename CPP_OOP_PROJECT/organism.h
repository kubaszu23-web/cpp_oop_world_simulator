#include <iostream>
using namespace std;
#pragma once
class World;

class Organism
{
protected:
    int strength;
    int positionX;
    int positionY;
    int initiative;
    int age;
    bool isdead=false;
    World *world;
    int lastTurnMultiplicaion;
public:
    Organism(int strength, int initiative, int x, int y, int age, World *world);
    virtual void action() = 0;
    virtual void collision(Organism *other) = 0;
    virtual void draw() = 0;
    int get_strength() const;
    int get_positionX() const;
    int get_positionY() const;
    int get_initiative() const;
    int get_lastTurnMultiplicaion();
    int get_age() const;
    void set_position(int x, int y);
    void set_lastTurnMultiplicaion(int i);
    void set_strength(int newStrength);
    void increase_age();
    void isDead(bool b);
    bool isDead();
    virtual bool hasDeflectedAttack(Organism& attacker);
    virtual std::string getSpecies() const = 0;
    virtual bool isAnimal() = 0;
    virtual ~Organism() {};
};
