#include "villainCharacter.h"
#include "typewriter.h"
#include "inventory.h"
#include <cstdlib>

int random_number(int min, int max)
{
    return min + std::rand() % (max - min + 1);
}

void enemyCharacter::displayStats() const
{
    baseCharacter::displayStats();
    typewriter("Attack Damage: "); std::cout << attackDamage << "\n";
    typewriter("Level: "); std::cout << level << "\n\n";
}

void Ogre::performAction(baseCharacter& player)
{
    float scale = 1.0;
    if (health <= 20) scale = 1.2;
    else if (health <= 40) scale = 1.1;
    else if (health <= 60) scale = 1.0;
    else if (health <= 80) scale = 0.9;
    else scale = 0.8;

    int action = (int)(random_number(1, 100) * scale);

    if (action >= 1 && action <= 8)
        typewriter("Boogre MISSES HIS ATTACK!\n");
    else if (action >= 9 && action <= 25)
    {
        typewriter("Boogre does 10 damage\n");
        player.takeDamage(attackDamage);
    }
    else if (action >= 26 && action <= 35)
    {
        typewriter("Boogre does 9 damage\n");
        player.takeDamage(attackDamage - 1);
    }
    else if (action >= 36 && action <= 45)
    {
        typewriter("Boogre does 11 damage\n");
        player.takeDamage(attackDamage + 1);
    }
    else if (action >= 46 && action <= 52)
    {
        typewriter("Boogre does 8 damage\n");
        player.takeDamage(attackDamage - 2);
    }
    else if (action >= 53 && action <= 59)
    {
        typewriter("Boogre does 12 damage\n");
        player.takeDamage(attackDamage + 2);
    }
    else if (action >= 60 && action <= 62)
    {
        typewriter("Boogre does 7 damage\n");
        player.takeDamage(attackDamage - 3);
    }
    else if (action >= 63 && action <= 65)
    {
        typewriter("Boogre does 13 damage\n");
        player.takeDamage(attackDamage + 3);
    }
    else if (action >= 66 && action <= 77)
    {
        if (health >= 90)
        {
            typewriter("Boogre does 10 damage\n");
            player.takeDamage(attackDamage);
        }
        else
        {
            typewriter("Boogre pops a chug jug\n");
            health += 10;
        }
    }
    else if (action >= 78 && action <= 91)
        typewriter("Boogre does some special thing\n");
    else
    {
        typewriter("Boogre is a little scaredy cat and runs away!\n");
        setFlee(true);
    }
}

//The Ogre drops a "Broken Club" weapon, some gold, and a bit of health recovery.
Loot Ogre::dropLoot() {
    Loot loot;
    loot.items.push_back(new Weapon("Broken Club", 1, 4.0f, 1, 20, false, 5));
    loot.gold = 15;
    loot.healthRecovery = 5;
    return loot;
}

void Chimera::performAction(baseCharacter& player)
{
    int justRoll = random_number(1, 100);
    double scaleFactor = 1.0;
    if (health > 40)
        scaleFactor = 0.8;
    else if (health < 25)
        scaleFactor = 1.1;
    else if (health < 12)
        scaleFactor = 1.2;

    int action = (int)(justRoll * scaleFactor);
    if (action >= 1 && action <= 12)
        typewriter("Chimera misses his attack no freaking way!\n");
    else if (action >= 13 && action <= 29)
    {
        typewriter("Chimera attacks, dealing 15 damage!\n");
        player.takeDamage(attackDamage);
    }
    else if (action >= 30 && action <= 40)
    {
        typewriter("Chimera does 14 damage\n");
        player.takeDamage(attackDamage - 1);
    }
    else if (action >= 41 && action <= 51)
    {
        typewriter("Chimera does 16 damage\n");
        player.takeDamage(attackDamage + 1);
    }
    else if (action >= 52 && action <= 58)
    {
        typewriter("Chimera does 13 damage\n");
        player.takeDamage(attackDamage - 2);
    }
    else if (action >= 59 && action <= 65)
    {
        typewriter("Chimera does 17 damage\n");
        player.takeDamage(attackDamage + 2);
    }
    else if (action >= 66 && action <= 69)
    {
        typewriter("Chimera does 12 damage\n");
        player.takeDamage(attackDamage - 3);
    }
    else if (action >= 70 && action <= 72)
    {
        typewriter("Chimera does 18 damage\n");
        player.takeDamage(attackDamage + 3);
    }
    else if (action >= 73 && action <= 87)
    {
        if (health >= 65)
        {
            typewriter("Chimera attacks, dealing 15 damage!\n");
            player.takeDamage(attackDamage);
        }
        else
        {
            typewriter("Chimera magically gains 10 health\n");
            health += 10;
        }
    }
    else if (action >= 88 && action <= 95)
        typewriter("Chimera does some special thing\n");
    else
    {
        typewriter("Chimera is a little scaredy cat and runs away!\n");
        setFlee(true);
    }
}

//The Chimera drops a "Chimera Scale" accessory, some gold, and a bit of health recovery.
Loot Chimera::dropLoot() {
    Loot loot;
    loot.items.push_back(new Accessory("Chimera Scale", 1, 0.3f, 1, 40, false, 5));
    loot.gold = 20;
    loot.healthRecovery = 10;
    return loot;
}

void Giant::performAction(baseCharacter& player)
{
    int justRoll = random_number(1, 100);
    double scaleFactor = 1.0;

    if (health > 60)
        scaleFactor = 0.9;
    else if (health < 40)
        scaleFactor = 1.1;
    else if (health < 20)
        scaleFactor = 1.2;
    
    int action = (int)(justRoll * scaleFactor);
    if (action >= 1 && action <= 4)
        typewriter("Giant, even with his massive fists, manages to miss somehow!!\n");
    else if (action >= 5 && action <= 29)
    {
        typewriter("Giant punches and deals 6 damage\n");
        player.takeDamage(attackDamage);
    }
    else if (action >= 30 && action <= 54)
    {
        typewriter("Giant deals 7 damage\n");
        player.takeDamage(attackDamage + 1);
    }
    else if (action >= 55 && action <= 64)
    {
        typewriter("Giant does 5 damage\n");
        player.takeDamage(attackDamage - 1);
    }
    else if (action >= 65 && action <= 75)
    {
        typewriter("Giant does a whopping 8 damage\n");
        player.takeDamage(attackDamage + 2);
    }
    else if (action >= 76 && action <= 77)
    {
        if (health >= 115)
        {
            typewriter("Giant punches and deals 6 damage\n");
            player.takeDamage(attackDamage);
        }
        else
        {
            typewriter("NOWAY RAREST MOMENT: THE GIANT HEALS\n");
            health += 10;
        }
    }
    else if (action >= 78 && action <= 94)
        typewriter("Giant does something special\n");
    else
    {
        typewriter("Giant tries to flee, lumbering away\n");
        setFlee(true);
    }
}

//The Giant drops a "Giant's Club" weapon, some gold, and no health recovery.
Loot Giant::dropLoot() {
    Loot loot;
    loot.items.push_back(new Weapon("Giant's Club", 1, 10.0f, 1, 100, false, 15));
    loot.gold = 30;
    loot.healthRecovery = 0;
    return loot;
}

void FinalBoss::performAction(baseCharacter& player) {
    int action = random_number(1, 100);
    if (action <= 10) {
        typewriter("Dreadlord Malakar unleashes a dark wave, but you dodge it!\n");
    } else if (action <= 30) {
        typewriter("Dreadlord Malakar strikes with his shadow blade for 30 damage!\n");
        player.takeDamage(attackDamage);
    } else if (action <= 50) {
        typewriter("Dreadlord Malakar casts a firestorm for 35 damage!\n");
        player.takeDamage(attackDamage + 5);
    } else if (action <= 65) {
        typewriter("Dreadlord Malakar drains your life, healing himself for 20!\n");
        player.takeDamage(20);
        health += 20;
    } else if (action <= 80) {
        typewriter("Dreadlord Malakar summons a shadow minion to attack for 25 damage!\n");
        player.takeDamage(25);
    } else if (action <= 95) {
        typewriter("Dreadlord Malakar shields himself, reducing your next attack!\n");
        this->setArmor(armor + 5);
    } else {
        typewriter("Dreadlord Malakar attempts to flee, but his pride keeps him fighting!\n");
    }
}

//The Final Boss drops a "Malakar's Shadow Blade" weapon, a "Crown of Victory" accessory, some gold, and health recovery.
Loot FinalBoss::dropLoot() {
    Loot loot;
    loot.items.push_back(new Weapon("Malakar's Shadow Blade", 1, 5.0f, 1, 500, false, 50));
    loot.items.push_back(new Accessory("Crown of Victory", 1, 1.0f, 1, 1000, false, 20));
    loot.gold = 1000;
    loot.healthRecovery = 100;
    return loot;
}