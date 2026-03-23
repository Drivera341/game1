#ifndef BATTLEDIALOGUE_H
#define BATTLEDIALOGUE_H

#include "mainCharacter.h"
#include "villainCharacter.h"
#include <string>

class BattleDialogue {
public:
    // Displays an in-battle story based on hero class, enemy type, and current health levels.
    static void displayBattleNarrative(const mainCharacter& hero, const enemyCharacter& enemy);
    static void exchangeDialogue(const mainCharacter& hero, const enemyCharacter& enemy); 
};

#endif
