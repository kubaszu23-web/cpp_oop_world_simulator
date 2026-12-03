#pragma once
#include "plant.h"

class Sow_thistle : public Plant {
public:
    Sow_thistle(int x, int y, World* w);
    string getSpecies() const override { return "Sow thistle"; }
    void draw() override;
    void action() override;
};