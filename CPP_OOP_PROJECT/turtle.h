#pragma once
#include "animals.h"

class Turtle : public Animal
{
public:
    Turtle(int x, int y, World *w);
    std::string getSpecies() const override { return "Turtle"; }
    void draw() override;
    void action(World &w);
    bool hasDeflectedAttack(Organism &attacker) override;
};