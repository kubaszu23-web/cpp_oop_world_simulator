#pragma once
#include "animals.h"

class Wolf : public Animal {
public:
    Wolf(int x, int y, World* w);
    string getSpecies() const override { return "Wolf"; }
    void draw() override;
};

