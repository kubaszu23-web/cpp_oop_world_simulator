#pragma once
#include "animals.h"

class Sheep : public Animal {
public:
    Sheep(int x, int y, World* w);
    std::string getSpecies() const override { return "Sheep"; }
    void draw() override;
};