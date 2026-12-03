#include "world.h"
#include <iostream>
using namespace std;
#include "organism.h"
#include <fstream>
#include <sstream>
// Animals
#include "wolf.h"
#include "sheep.h"
#include "fox.h"
#include "turtle.h"
#include "antelope.h"
#include "human.h"
// Plants
#include "grass.h"
#include "sow_thistle.h"
#include "guarana.h"
#include "belladonna.h"
#include "sosnowskys_hogweed.h"

World::World(int w, int h) : width(w), height(h), abilityRequest(false)
{
    map.resize(width * height, nullptr);
}
Organism *World::getOrganismFromXY(int x, int y)
{
    if (x < 0 || x >= this->width || y < 0 || y >= this->height)
    {
        return nullptr;
    }
    int index = (y * this->width) + x;
    return map[index];
}
int World::getHeight()
{
    return height;
}
int World::getWidth()
{
    return width;
}
bool World::isPositionValid(int x, int y)
{
    return (x >= 0 && x < width && y >= 0 && y < height);
}
void World::removeOrganism(Organism *o)
{
    if (o == nullptr)
        return;
    int index = (o->get_positionY() * this->width) + o->get_positionX();
    if (map[index] == o)
    {
        map[index] = nullptr;
    }
    o->isDead(true);
}
void World::cleanUpDeads()
{
    for (int i = organisms_queue.size() - 1; i >= 0; i--)
    {
        Organism *o = organisms_queue[i];
        if (o->isDead())
        {
            delete o;
            organisms_queue.erase(organisms_queue.begin() + i);
        }
    }
}
void World::drawWorld()
{
    for (int i = 0; i < height; i++)
    {
        for (int a = 0; a < width; a++)
        {
            if (this->map[a + i * width] != nullptr)
            {
                this->map[a + i * width]->draw();
                cout << " ";
            }
            else
                cout << ". ";
        }
        cout << endl;
    }
}
void World::sortOrganisms()
{
    int n = organisms_queue.size();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            // initiative
            if (organisms_queue[j]->get_initiative() < organisms_queue[j + 1]->get_initiative())
            {
                std::swap(organisms_queue[j], organisms_queue[j + 1]);
            }
            // age if initiative is equal
            else if (organisms_queue[j]->get_initiative() == organisms_queue[j + 1]->get_initiative())
            {
                if (organisms_queue[j]->get_age() < organisms_queue[j + 1]->get_age())
                {
                    std::swap(organisms_queue[j], organisms_queue[j + 1]);
                }
            }
        }
    }
}
void World::makeTurn()
{
    sortOrganisms();
    int numbOForganisms = organisms_queue.size();
    for (int i = 0; i < numbOForganisms; i++)
    {
        if (!organisms_queue[i]->isDead())
        {
            organisms_queue[i]->increase_age();
            organisms_queue[i]->action();
        }
    }
    for (int i = organisms_queue.size() - 1; i >= 0; i--)
    {
        organisms_queue[i]->set_lastTurnMultiplicaion(0);
    }
    cleanUpDeads();
}
void World::setOrganism(std::string species, int x, int y)
{
    if (!isPositionValid(x, y))
        return;
    if (getOrganismFromXY(x, y) != nullptr)
        return;
    Organism *newOrg = nullptr;
    if (species == "Wolf")
        newOrg = new Wolf(x, y, this);
    else if (species == "Sheep")
        newOrg = new Sheep(x, y, this);
    else if (species == "Fox")
        newOrg = new Fox(x, y, this);
    else if (species == "Turtle")
        newOrg = new Turtle(x, y, this);
    else if (species == "Antelope")
        newOrg = new Antelope(x, y, this);
    else if (species == "Human")
        newOrg = new Human(x, y, this);
    else if (species == "Grass")
        newOrg = new Grass(x, y, this);
    else if (species == "Sow thistle")
        newOrg = new Sow_thistle(x, y, this);
    else if (species == "Guarana")
        newOrg = new Guarana(x, y, this);
    else if (species == "Belladonna")
        newOrg = new Belladonna(x, y, this);
    else if (species == "Sosnowsky's hogweed")
        newOrg = new Sosnowskys_hogweed(x, y, this);
    if (newOrg != nullptr)
    {
        organisms_queue.push_back(newOrg);
        map[y * width + x] = newOrg;
    }
}
void World::setOrganism(Organism *o, int x, int y)
{
    if (isPositionValid(x, y))
    {
        map[y * this->width + x] = o;
    }
}
World::~World()
{
    for (Organism *o : organisms_queue)
    {
        delete o;
    }
    organisms_queue.clear();
}
int World::getHumanMove()
{
    return humanMove;
}
void World::setHumanMove(int move)
{
    humanMove = move;
}
bool World::getAbilityRequest()
{
    return abilityRequest;
}
void World::setAbilityRequest(bool state)
{
    abilityRequest = state;
}
Point World::findRandomFreeNeighbor(int x, int y)
{
    Point freeSpots[8];
    int count = 0;
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            if (dx == 0 && dy == 0)
                continue;
            int checkX = x + dx;
            int checkY = y + dy;
            if (this->isPositionValid(checkX, checkY))
            {
                if (this->getOrganismFromXY(checkX, checkY) == nullptr)
                {
                    freeSpots[count].x = checkX;
                    freeSpots[count].y = checkY;
                    count++;
                }
            }
        }
    }
    if (count > 0)
    {
        int index = rand() % count;
        return freeSpots[index];
    }
    Point noSpot = {-1, -1};
    return noSpot;
}
void World::saveState(std::string filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Error: Could not open file for saving!" << std::endl;
        return;
    }

    file << width << " " << height << std::endl;

    for (Organism *o : organisms_queue)
    {
        if (o->isDead())
            continue;

        file << o->getSpecies() << " "
             << o->get_positionX() << " "
             << o->get_positionY() << " "
             << o->get_strength() << " "
             << o->get_age();

        if (o->getSpecies() == "Human")
        {
            Human *h = static_cast<Human *>(o);
            file << " " << h->getAbilityDuration() << " " << h->get_abilityCooldown();
        }
        file << std::endl;
    }

    file.close();
    std::cout << "Game state saved to " << filename << std::endl;
}

void World::loadState(std::string filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Error: Could not open save file!" << std::endl;
        return;
    }

    for (Organism *o : organisms_queue)
    {
        delete o;
    }
    organisms_queue.clear();
    map.assign(width * height, nullptr);
    int newW, newH;
    file >> newW >> newH;
    this->width = newW;
    this->height = newH;
    map.resize(width * height, nullptr);

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        std::stringstream ss(line);
        std::string species;
        int x, y, str, age;

        ss >> species >> x >> y >> str >> age;
        this->setOrganism(species, x, y);
        Organism *last = organisms_queue.back();
        last->set_strength(str);
        if (species == "Human")
        {
            int duration, cooldown;
            ss >> duration >> cooldown;
            Human *h = static_cast<Human *>(last);
            h->setAbilityDuration(duration);
            h->set_abilityCooldown(cooldown);
        }
    }

    file.close();
    std::cout << "Game state loaded from " << filename << std::endl;
}