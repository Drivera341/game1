#include "battleDialogue.h"
#include "typewriter.h"
#include "mainCharacter.h"
#include "villainCharacter.h"
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <vector>
#include <iostream>

//Static variables for tracking health and narrative state.
static int lastHeroHealth = -1;
static int lastEnemyHealth = -1;
static bool openingPrinted = false;

//Helper: case-insensitive substring search.
static bool containsCaseInsensitive(const std::string& str, const std::string& sub) {
    std::string strLower = str, subLower = sub;
    std::transform(strLower.begin(), strLower.end(), strLower.begin(), ::tolower);
    std::transform(subLower.begin(), subLower.end(), subLower.begin(), ::tolower);
    return strLower.find(subLower) != std::string::npos;
}

//Displays the battle narrative.
void BattleDialogue::displayBattleNarrative(const mainCharacter& hero, const enemyCharacter& enemy) {
    //First-time initialization.
    if (lastHeroHealth == -1 || lastEnemyHealth == -1) {
        lastHeroHealth = hero.getHealth();
        lastEnemyHealth = enemy.getHealth();
        openingPrinted = false;
    }
    
    //Check for significant change in health.
    bool significantChange = (std::abs(hero.getHealth() - lastHeroHealth) >= 10 ||
                              std::abs(enemy.getHealth() - lastEnemyHealth) >= 10);
    if (openingPrinted && !significantChange)
        return;
    
    //Update stored health values.
    lastHeroHealth = hero.getHealth();
    lastEnemyHealth = enemy.getHealth();
    openingPrinted = true;

    std::ostringstream narrative;
    std::string heroClass = hero.getClass();
    if (heroClass == "Warrior")
        narrative << "With a fierce battle cry, you, the stalwart Warrior, lock eyes with your foe. ";
    else if (heroClass == "Wizard")
        narrative << "Mystical magic surrounds you, the wise Wizard, as you prepare your spells. ";
    else if (heroClass == "Assassin")
        narrative << "Silently, you, the cunning Assassin, eye your enemy from the shadows. ";
    else
        narrative << "You step into battle, prepared for anything. ";

    std::string enemyName = enemy.getName();
    if (containsCaseInsensitive(enemyName, "Ogre"))
        narrative << "The hulking form of Boogre the Oogre looms before you, its roar shaking the ground. ";
    else if (containsCaseInsensitive(enemyName, "Chimera"))
        narrative << "The multi-headed Chimera snarls, each head whispering a dark secret. ";
    else if (containsCaseInsensitive(enemyName, "Giant"))
        narrative << "A massive Giant towers over you, each step shaking the earth. ";
    else
        narrative << "Your enemy, mysterious and unpredictable, awaits your next move. ";

    if (hero.getHealth() < 30)
        narrative << "\nYour vision blurs as wounds take their toll...";
    else if (enemy.getHealth() < 30)
        narrative << "\nYour foe staggers; an opening presents itself...";
    else
        narrative << "\nThe battle rages on with relentless fury...";

    narrative << "\nWhat will you do next?";
    typewriter(narrative.str(), 40);
    std::cout << "\n\n";
}

//Exchanges dynamic dialogue between hero and enemy using 20 unique phrases each.
void BattleDialogue::exchangeDialogue(const mainCharacter& hero, const enemyCharacter& enemy) {
    //Do not exchange dialogue if either has fled or been defeated.
    if (hero.getFlee() || enemy.getFlee() || hero.getHealth() <= 0 || enemy.getHealth() <= 0)
        return;
    
    std::vector<std::string> heroPhrases = {
        hero.getName() + " (the " + hero.getClass() + "): For honor and glory!",
        hero.getName() + " (the " + hero.getClass() + "): I fight with unyielding courage!",
        hero.getName() + " (the " + hero.getClass() + "): My strength comes from within!",
        hero.getName() + " (the " + hero.getClass() + "): I shall not be defeated!",
        hero.getName() + " (the " + hero.getClass() + "): Today, I etch my legend!",
        hero.getName() + " (the " + hero.getClass() + "): My resolve burns brighter than flames!",
        hero.getName() + " (the " + hero.getClass() + "): Every strike brings me closer to victory!",
        hero.getName() + " (the " + hero.getClass() + "): I stand unbroken against adversity!",
        hero.getName() + " (the " + hero.getClass() + "): My spirit roars like thunder!",
        hero.getName() + " (the " + hero.getClass() + "): I am the storm that will crush you!",
        hero.getName() + " (the " + hero.getClass() + "): My sword sings the song of justice!",
        hero.getName() + " (the " + hero.getClass() + "): I channel the power of ancient legends!",
        hero.getName() + " (the " + hero.getClass() + "): With every breath, I grow stronger!",
        hero.getName() + " (the " + hero.getClass() + "): I fight not just for myself, but for all!",
        hero.getName() + " (the " + hero.getClass() + "): The gods favor my valor!",
        hero.getName() + " (the " + hero.getClass() + "): I defy fate with every strike!",
        hero.getName() + " (the " + hero.getClass() + "): My heart is my truest weapon!",
        hero.getName() + " (the " + hero.getClass() + "): I will turn the tide of battle!",
        hero.getName() + " (the " + hero.getClass() + "): Legends are born on battlefields!",
        hero.getName() + " (the " + hero.getClass() + "): I embrace this challenge with unwavering resolve!"
    };

    std::vector<std::string> enemyPhrases = {
        enemy.getName() + ": Your efforts are meaningless!",
        enemy.getName() + ": I will crush your spirit!",
        enemy.getName() + ": Prepare to be obliterated!",
        enemy.getName() + ": I feast on the weak!",
        enemy.getName() + ": Your defeat is inevitable!",
        enemy.getName() + ": I am the harbinger of despair!",
        enemy.getName() + ": Surrender and save yourself the agony!",
        enemy.getName() + ": Your valor is laughable!",
        enemy.getName() + ": I have no time for your insolence!",
        enemy.getName() + ": Today, you perish!",
        enemy.getName() + ": I will show you true terror!",
        enemy.getName() + ": Your blood will stain this ground!",
        enemy.getName() + ": I am the darkness that consumes hope!",
        enemy.getName() + ": Resistance is futile!",
        enemy.getName() + ": I will tear you apart limb from limb!",
        enemy.getName() + ": Your end is written in the stars!",
        enemy.getName() + ": I strike with the fury of a thousand storms!",
        enemy.getName() + ": Your cries will be music to my ears!",
        enemy.getName() + ": I have devoured heroes before you!",
        enemy.getName() + ": Your fate is sealed, mortal!"
    };

    //Health-dependent dialogue adjustments
    if (hero.getHealth() < 30) {
        typewriter(hero.getName() + " (the " + hero.getClass() + "): I'm barely holding on...\n", 40);
    } else if (enemy.getHealth() < 30) {
        typewriter(enemy.getName() + ": I'm wounded, but my rage burns on!\n", 40);
    } else {
        int heroIndex = std::rand() % heroPhrases.size();
        typewriter(heroPhrases[heroIndex] + "\n", 40);
    }
    
    int enemyIndex = std::rand() % enemyPhrases.size();
    typewriter(enemyPhrases[enemyIndex] + "\n", 40);
}
