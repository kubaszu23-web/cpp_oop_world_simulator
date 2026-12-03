#pragma once
#include "plant.h"

class Sosnowskys_hogweed : public Plant {
public:
    Sosnowskys_hogweed(int x, int y, World* w);
    string getSpecies() const override { return "Sosnowskys hogweed"; }
    void draw() override;
    void action() override;
    void collision(Organism *other) override;
};