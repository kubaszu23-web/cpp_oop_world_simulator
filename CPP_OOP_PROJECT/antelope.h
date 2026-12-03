#pragma once
#include "animals.h"

class Antelope : public Animal
{
public:
    Antelope(int x, int y, World *w);
    std::string getSpecies() const override { return "Antelope"; }
    void draw() override;
    void action();
    void collision(Organism *other);
    bool hasDeflectedAttack(Organism& attacker) override;
};