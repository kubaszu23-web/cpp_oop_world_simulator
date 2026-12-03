#pragma once
#include "plant.h"

class Grass : public Plant {
public:
    Grass(int x, int y, World* w);
    string getSpecies() const override { return "Grass"; }
    void draw() override;
};