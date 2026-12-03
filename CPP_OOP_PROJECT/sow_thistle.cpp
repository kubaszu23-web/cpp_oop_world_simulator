#include "sow_thistle.h"
#include <iostream>
#include "world.h"
#define ATTEMPTS 3
Sow_thistle::Sow_thistle(int x, int y, World *w)
    : Plant(0, 0, x, y, 0, w) {}

void Sow_thistle::draw()
{
    std::cout << "s";
}
void Sow_thistle::action()
{
    for (int i = 0; i < ATTEMPTS; i++)
    {
        Plant::action();
    }
}