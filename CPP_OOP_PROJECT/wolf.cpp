#include "wolf.h"
#include <iostream>

Wolf::Wolf(int x, int y, World* w) 
    : Animal(9, 5, x, y, 0, w) {}

void Wolf::draw() {
    std::cout << "W"; 
}