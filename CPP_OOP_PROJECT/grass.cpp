#include "grass.h"
#include <iostream>

Grass::Grass(int x, int y, World* w) 
    : Plant(0, 0, x, y, 0, w) {}

void Grass::draw() {
    std::cout << ","; 
}