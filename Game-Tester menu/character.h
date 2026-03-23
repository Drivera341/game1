#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>
#include <string>


//Base class for all characters in the game
class baseCharacter
{
protected:
    std::string name;
    int health;
    int stamina;
    int armor;
    bool flee;

public:
    //Constructor for baseCharacter
    baseCharacter(std::string charName, int hp, int stam, int arm)
        : name(charName), health(hp), stamina(stam), armor(arm), flee(false)
    {}

    //Methods to be overridden by derived classes
    virtual void displayStats() const;

    //Method to take damage
    virtual void takeDamage(int attackDamage);
    
    //Getters and setters
    int getHealth() const { return health; }
    void setHealth(int h) { health = h; }
    bool getFlee() const { return flee; }
    void setFlee(bool value) { flee = value; }
    std::string getName() const { return name; }

    //Garbage collection
    virtual ~baseCharacter() {}
};

#endif
