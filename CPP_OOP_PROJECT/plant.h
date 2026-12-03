#include "organism.h"
#pragma once
#include <string>
class Plant : public Organism
{
public:
    void action() override;
    void collision(Organism *other) override;
    Plant(int strength, int initiative, int x, int y, int age, World *world);
    bool isAnimal() override;
    virtual ~Plant() {};
};