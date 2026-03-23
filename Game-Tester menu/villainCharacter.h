#ifndef ENEMY_CHARACTER_H
#define ENEMY_CHARACTER_H

#include "character.h"
#include "inventory.h"
#include <vector>

//Structure for loot dropped by an enemy.
struct Loot {
    std::vector<Item*> items; //Items dropped.
    int gold;                 //Amount of gold.
    int healthRecovery;       //Health recovery amount.
};

int random_number(int min, int max);

class enemyCharacter : public baseCharacter {

protected:
    int attackDamage;
    int level;
    float positionX;
    float positionY;

public:
    enemyCharacter(std::string charName, int hp, int stam, int arm, int atkdmg, int lev, float posX, float posY)
        : baseCharacter(charName, hp, stam, arm), attackDamage(atkdmg), level(lev), positionX(posX), positionY(posY) {}

    //Destructor
    virtual ~enemyCharacter() = default;
    
    void displayStats() const override;
    
    virtual void performAction(baseCharacter &player) = 0;
    
    virtual Loot dropLoot() = 0;
    
    int getAttackDamage() const { return attackDamage; }
    void setAttackDamage(int dmg) { attackDamage = dmg; }
    void setArmor(int value) { armor = value; }
};

//Derived classes for different enemy types

class Ogre : public enemyCharacter {
public:
    Ogre() : enemyCharacter("BoogreTheOogre", 100, 1, 0, 10, 1, 1.0f, 1.0f) {}
    void performAction(baseCharacter& player) override;
    Loot dropLoot() override;
};

class Chimera : public enemyCharacter {
public:
    Chimera() : enemyCharacter("Chimera", 75, 1, 0, 15, 1, 1.0f, 1.0f) {}
    void performAction(baseCharacter& player) override;
    Loot dropLoot() override;
};

class Giant : public enemyCharacter {
public:
    Giant() : enemyCharacter("Giant", 125, 1, 0, 6, 1, 1.0f, 1.0f) {}
    void performAction(baseCharacter& player) override;
    Loot dropLoot() override;
};

class FinalBoss : public enemyCharacter {
public:
    FinalBoss() : enemyCharacter("Dreadlord Malakar", 250, 2, 5, 30, 3, 10.0f, 10.0f) {}
    void performAction(baseCharacter& player) override;
    Loot dropLoot() override;
};

#endif //ENEMY_CHARACTER_H
