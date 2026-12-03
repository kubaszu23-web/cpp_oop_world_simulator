#pragma once
#include "animals.h"

class Human : public Animal {
private:
    int abilityDuration;
    int abilityCooldown; 
public:
    Human(int x, int y, World* w);
    std::string getSpecies() const override { return "Human"; }
    void draw() override;
    void action() override;
    bool hasDeflectedAttack(Organism& attacker);
    void activateAbility(World* w);
    int getAbilityDuration();
    int get_abilityCooldown();
    void setAbilityDuration(int ad);
    void set_abilityCooldown(int ac);
};