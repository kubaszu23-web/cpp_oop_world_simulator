#pragma once
#include <vector>
#include <string>
struct Point {
    int x, y;
};
class Organism;

class World
{
private:
    int width;
    int height;
    int humanMove;
    bool abilityRequest;
    std::vector<Organism*> map;
public:
    std::vector<Organism*> organisms_queue;
    World(int W, int H);
    void drawWorld();
    void makeTurn();
    void sortOrganisms();
    void setOrganism(Organism* o,int x, int y);
    void setOrganism(std::string species,int x, int y);
    void setHumanMove(int move);
    void setAbilityRequest(bool state);
    void removeOrganism(Organism* o);
    Point findRandomFreeNeighbor(int x, int y);
    int getWidth();
    int getHeight();
    int getHumanMove();
    bool getAbilityRequest();
    void cleanUpDeads();
    bool isPositionValid(int x , int y);
    Organism* getOrganismFromXY(int x, int y);
    void saveState(std::string filename);
    void loadState(std::string filename);
    ~World();
};

