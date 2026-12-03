#pragma once
#include "plant.h"

class Belladonna : public Plant {
public:
    Belladonna(int x, int y, World* w);
    string getSpecies() const override { return "Belladonna"; }
    void draw() override;
    void collision(Organism *other) override;
};