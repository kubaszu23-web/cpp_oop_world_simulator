#pragma once
#include "animals.h"

class Fox : public Animal {
public:
    Fox(int x, int y, World* w);
    std::string getSpecies() const override { return "Fox"; }
    void draw() override;
    void action();
};