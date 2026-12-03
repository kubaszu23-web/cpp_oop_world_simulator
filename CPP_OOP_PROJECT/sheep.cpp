#include "sheep.h"
#include <iostream>

Sheep::Sheep(int x, int y, World* w) 
    : Animal(4, 4, x, y, 0, w) {}

void Sheep::draw() {
    std::cout << "S";
}