#pragma once
#include "plant.h"

class Guarana : public Plant {
public:
    Guarana(int x, int y, World* w);
    string getSpecies() const override { return "Guarana"; }
    void draw() override;
    void collision(Organism *other) override;
};