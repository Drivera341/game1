#include "character.h"
#include "typewriter.h"

void baseCharacter::displayStats() const
{
    typewriter("\nName: " + name);
    typewriter("\nHealth: "); std::cout << health;
    typewriter("\nStamina: "); std::cout << stamina;
    typewriter("\nArmor: "); std::cout << armor << "\n";
}

void baseCharacter::takeDamage(int attackDamage)
{
    //Reduce the incoming damage based on armor
    int reducedDamage = attackDamage - armor;

    //Ensure the damage is not negative
    if (reducedDamage < 0)
        reducedDamage = 0;

    //Subtract the reduced damage from health
    health -= reducedDamage;
    typewriter(name + " takes "); std::cout << reducedDamage; typewriter(" damage\n");

    //Ensure health does not go below zero
    if (health < 0)
        health = 0;

    if (health == 0)
    {
        std::cout << name; typewriter(" has been defeated!\n");
    }
}
