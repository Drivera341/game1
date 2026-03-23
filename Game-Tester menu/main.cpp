#include <iostream>
#include <string>
#include <random> //not neccesary for this code, unless we want a better random later.
#include <cstdlib>
#include <ctime>
#include <memory>
#include <limits>
#include <vector>
#include <SFML/Audio.hpp>
#include "villainCharacter.h"
#include "inventory.h"
#include "mainCharacter.h"
#include "shop.h"
#include "typewriter.h"
#include "dialogue.h"
#include "battleDialogue.h"
#include "GameMap.h"
#include "globals.h"
#include <thread>
#include <atomic>
#include <array>

//Track defeated monsters: Ogre, Chimera, Giant
static std::array<bool, 3> defeatedMonsters = {false, false, false};

std::unique_ptr<GameMap> gameMap = nullptr;

mainCharacter* chooseCharacter()
{
	int choice1;
	typewriter("\n1) Warrior\n2) Wizard\n3) Assassin\n");
	std::cin >> choice1;

	if (choice1 == 1)
	{
		return new Warrior();
	}
	else if (choice1 == 2)
	{
		return new Wizard();
	}
	else if (choice1 == 3)
	{
		return new Assassin();
	}
	else
	{
		typewriter("Invalid choice, please choose again.");
		return chooseCharacter();
	}
}

//Threaded function to play music
void threadedMusicLoop(std::atomic<bool>& keepPlaying, const std::string& filePath) {
    sf::Music music;
    while (keepPlaying) {
        if (music.getStatus() == sf::SoundSource::Status::Stopped) {
            if (!music.openFromFile(filePath)) {
                std::cerr << "Error: Could not load music file: " << filePath << std::endl;
                return;
            }
            music.play();
        }
        sf::sleep(sf::milliseconds(100));
    }
    music.stop();
}

/// @brief Function to handle the battle between the hero and the enemy.
void battle(mainCharacter& hero, enemyCharacter& enemy)
{

    //Play music in a separate thread
    std::atomic<bool> keepPlaying(true);
    std::thread musicThread(threadedMusicLoop, std::ref(keepPlaying), "Adventure RPG Essentials Music Pack/MP3/Cuts/05a Battle Theme.mp3");
    bool fled = false;
    while (hero.getHealth() > 0 && enemy.getHealth() > 0)
    {
        if (enemy.getFlee()) { fled = true; break; } //Check if enemy fled
        if (hero.getArmor() != 2) { hero.setArmor(2); } //Set armor to a default value, adjust as needed
        hero.setStamina(10); //Set stamina to a default value, adjust as needed
        hero.displayStats(); //Display hero stats
        enemy.displayStats();//Display enemy stats

        BattleDialogue::displayBattleNarrative(hero, enemy); //Display battle narrative
        if (hero.getStamina() > 0) { hero.performAction(enemy); } //Prompt hero for action
        else { std::cout << "You don't have enough stamina to perform any actions! Wait to regain stamina"; }
        if (hero.getFlee()) { std::cout << hero.getName(); typewriter(" has fled the battle!\n"); fled = true; break; }
        if (enemy.getHealth() > 0) { enemy.performAction(hero); }
        BattleDialogue::exchangeDialogue(hero, enemy);
        BattleDialogue::displayBattleNarrative(hero, enemy);
    }
    keepPlaying = false;
    musicThread.join();

    if (fled) { std::cout << "\n"; }
    else if (hero.getHealth() <= 0) { typewriter("You have been defeated!\n"); }
    else { typewriter("You have defeated the monster!\n"); }

    //Process loot if the enemy is defeated.
    if (enemy.getHealth() <= 0) {
        typewriter("The enemy dropped loot!\n");
        Loot loot = enemy.dropLoot(); //Get loot from the enemy
        if (loot.gold > 0) { typewriter("You picked up " + std::to_string(loot.gold) + " gold.\n"); hero.setGold(hero.getGold() + loot.gold); }
        if (loot.healthRecovery > 0) { typewriter("You recovered " + std::to_string(loot.healthRecovery) + " health.\n"); hero.addHealth(loot.healthRecovery); }
        for (Item* item : loot.items) { typewriter("You found a " + item->getName() + "!\n"); hero.addItemToInventory(item); }
    }
}

//Function to return to the overworld map.
void returnToOverworld(mainCharacter& player) {
    if (!gameMap) {
        gameMap = std::make_unique<GameMap>();
    }
    gameMap->start(player);
}

void enterBattle(mainCharacter& player)
{
    typewriter("You chose enter battle\n");
    //Only allow battles with undefeated monsters
    std::vector<int> availableMonsters;
    for (int i = 0; i < 3; ++i) {
        if (!defeatedMonsters[i]) availableMonsters.push_back(i);
    }
    if (availableMonsters.empty()) {
        //All monsters defeated, triggers final boss
        typewriter("All monsters defeated! You now face the final boss.\n");
        std::unique_ptr<enemyCharacter> finalBoss = std::make_unique<FinalBoss>();
        finalBoss->setHealth(1); //Malakar is defeated in one blow for game testing
        battle(player, *finalBoss);
        if (player.getHealth() > 0) {
            typewriter("\nCongratulations! You have defeated Dreadlord Malakar and completed the game!\n");
            typewriter("Thank you for playing.\n");
            exit(0);
        }
        return;
    }
    //Randomly select from undefeated monsters
    int idx = availableMonsters[random_number(0, (int)availableMonsters.size() - 1)];
    std::unique_ptr<enemyCharacter> enemy;
    switch (idx) {
        case 0:
            typewriter("monster 1 (Ogre)\n");
            enemy = std::make_unique<Ogre>();
            break;
        case 1:
            typewriter("monster 2 (Chimera)\n");
            enemy = std::make_unique<Chimera>();
            break;
        case 2:
            typewriter("monster 3 (Giant)\n");
            enemy = std::make_unique<Giant>();
            break;
    }
    //Set enemy health to 100 for testing
    int prevHealth = enemy->getHealth();
    battle(player, *enemy);
    //If defeated, mark as defeated
    if (enemy->getHealth() <= 0 && player.getHealth() > 0) {
        defeatedMonsters[idx] = true;

        //Check if all monsters are now defeated
        bool allDefeated = true;
        for (bool d : defeatedMonsters) if (!d) allDefeated = false;
        
        if (allDefeated) {
            typewriter("You have defeated all monsters! Prepare for the final boss...\n");
            std::unique_ptr<enemyCharacter> finalBoss = std::make_unique<FinalBoss>();
            finalBoss->setHealth(1); //Malakar is defeated in one blow
            battle(player, *finalBoss);
            if (player.getHealth() > 0) {
                typewriter("\nCongratulations! You have defeated Dreadlord Malakar and completed the game!\n");
                typewriter("Thank you for playing.\n");
                exit(0);
            }
        }
    }
}

//Function to enter the shop
void enterShop(mainCharacter& player) {
    std::atomic<bool> keepPlaying(true);
    std::thread musicThread(threadedMusicLoop, std::ref(keepPlaying), "Adventure RPG Essentials Music Pack/MP3/Cuts/02a Town Theme.mp3");
    bool running = true;
    Shop shop;
    shop.populateShop();
    std::string playerClass = player.getClass();    //Get the player's class

    while (running)
    {
        typewriter("\n--- Shop Menu ---\n1. View Items by Category\n2. Buy Items by Category\n3. Sell Items by Category\n4. Exit Shop\nChoose an option: ");
        int option;
        std::cin >> option;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
        //Check if the input is valid
        switch (option) {
            case 1: {
                typewriter("Select category to view: 1. Weapons 2. Armor 3. Potions 4. Accessories\nEnter number: ");
                std::string catChoice;
                std::getline(std::cin, catChoice);
                for (auto it = shop.shopItems.begin(); it != shop.shopItems.end(); ++it) {
                    Item* item = *it;   //Get the item from the shop
                    //Check if the item is of the selected category and matches the player's class
                    bool show = false;
                    if (catChoice == "1" && dynamic_cast<Weapon*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Sword" || item->getName() == "Axes" || item->getName() == "Spears" || item->getName() == "Catapult")) ||
                            (playerClass == "Wizard" && (item->getName() == "Wand" || item->getName() == "Staff" || item->getName() == "Mouse Wanderer" || item->getName() == "Crystal Orb")) ||
                            (playerClass == "Assassin" && (item->getName() == "Knives" || item->getName() == "Bows" || item->getName() == "Darts" || item->getName() == "Stones")))
                            show = true;
                    } else if (catChoice == "2" && dynamic_cast<Armor*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Plate Armor" || item->getName() == "Chainmail" || item->getName() == "Shield" || item->getName() == "Helm Of Valor")) ||
                            (playerClass == "Wizard" && (item->getName() == "Robes" || item->getName() == "Cloak Of Wisdom" || item->getName() == "Magic Barrier" || item->getName() == "Hat Of Insight")) ||
                            (playerClass == "Assassin" && (item->getName() == "Leather Armor" || item->getName() == "Shadow Suit" || item->getName() == "Silent Boots" || item->getName() == "Hood Of Shadows")))
                            show = true;
                    } else if (catChoice == "3" && dynamic_cast<Potion*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Strength Potion" || item->getName() == "Healing Potion" || item->getName() == "Endurance Tonic" || item->getName() == "Rage Elixir")) ||
                            (playerClass == "Wizard" && (item->getName() == "Mana Elixir" || item->getName() == "Health Regen Potion" || item->getName() == "Arcane Shield" || item->getName() == "Energy Elixir")) ||
                            (playerClass == "Assassin" && (item->getName() == "Poison" || item->getName() == "Stealth Serum" || item->getName() == "Smoke Bomb" || item->getName() == "Shadow Oil")))
                            show = true;
                    } else if (catChoice == "4" && dynamic_cast<Accessory*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Strength Amulet" || item->getName() == "Stamina Belt" || item->getName() == "Warriors Charm" || item->getName() == "Battle Gauntlets")) ||
                            (playerClass == "Wizard" && (item->getName() == "Wizards Ring" || item->getName() == "Orb Of Power" || item->getName() == "Necklace Of Spells" || item->getName() == "Mystic Bracelets")) ||
                            (playerClass == "Assassin" && (item->getName() == "Assassins Pendant" || item->getName() == "Cloak Of Evasion" || item->getName() == "Dagger Sheath" || item->getName() == "Gloves Of Dexterity")))
                            show = true;
                    }
                    if (show) item->display();
                }
                break;
            }
            case 2: {
                typewriter("Select category to buy: 1. Weapons 2. Armor 3. Potions 4. Accessories\nEnter number: ");
                std::string catChoice;  //Get the category choice from the user
                std::getline(std::cin, catChoice);
                std::vector<Item*> filteredItems; //Vector to store filtered items

                //Filter items based on the selected category and player's class
                for (auto it = shop.shopItems.begin(); it != shop.shopItems.end(); ++it) {
                    Item* item = *it;   //Get the item from the shop
                    bool show = false;

                    //Check if the item is of the selected category and matches the player's class
                    //This is a bit redundant, but it makes it easier to read
                    //We could also use a switch statement here, but it would be less readable
                    if (catChoice == "1" && dynamic_cast<Weapon*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Sword" || item->getName() == "Axes" || item->getName() == "Spears" || item->getName() == "Catapult")) ||
                            (playerClass == "Wizard" && (item->getName() == "Wand" || item->getName() == "Staff" || item->getName() == "Mouse Wanderer" || item->getName() == "Crystal Orb")) ||
                            (playerClass == "Assassin" && (item->getName() == "Knives" || item->getName() == "Bows" || item->getName() == "Darts" || item->getName() == "Stones")))
                            show = true;
                    } else if (catChoice == "2" && dynamic_cast<Armor*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Plate Armor" || item->getName() == "Chainmail" || item->getName() == "Shield" || item->getName() == "Helm Of Valor")) ||
                            (playerClass == "Wizard" && (item->getName() == "Robes" || item->getName() == "Cloak Of Wisdom" || item->getName() == "Magic Barrier" || item->getName() == "Hat Of Insight")) ||
                            (playerClass == "Assassin" && (item->getName() == "Leather Armor" || item->getName() == "Shadow Suit" || item->getName() == "Silent Boots" || item->getName() == "Hood Of Shadows")))
                            show = true;
                    } else if (catChoice == "3" && dynamic_cast<Potion*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Strength Potion" || item->getName() == "Healing Potion" || item->getName() == "Endurance Tonic" || item->getName() == "Rage Elixir")) ||
                            (playerClass == "Wizard" && (item->getName() == "Mana Elixir" || item->getName() == "Health Regen Potion" || item->getName() == "Arcane Shield" || item->getName() == "Energy Elixir")) ||
                            (playerClass == "Assassin" && (item->getName() == "Poison" || item->getName() == "Stealth Serum" || item->getName() == "Smoke Bomb" || item->getName() == "Shadow Oil")))
                            show = true;
                    } else if (catChoice == "4" && dynamic_cast<Accessory*>(item)) {
                        if ((playerClass == "Warrior" && (item->getName() == "Strength Amulet" || item->getName() == "Stamina Belt" || item->getName() == "Warriors Charm" || item->getName() == "Battle Gauntlets")) ||
                            (playerClass == "Wizard" && (item->getName() == "Wizards Ring" || item->getName() == "Orb Of Power" || item->getName() == "Necklace Of Spells" || item->getName() == "Mystic Bracelets")) ||
                            (playerClass == "Assassin" && (item->getName() == "Assassins Pendant" || item->getName() == "Cloak Of Evasion" || item->getName() == "Dagger Sheath" || item->getName() == "Gloves Of Dexterity")))
                            show = true;
                    }
                    if (show) filteredItems.push_back(item);
                }
                if (filteredItems.empty()) {
                    typewriter("No items available in this category.\n");
                    break;
                }
                for (size_t i = 0; i < filteredItems.size(); ++i) {
                    std::cout << (i+1) << ". ";
                    filteredItems[i]->display();
                }
                typewriter("Select item number to buy: ");
                int selection;
                std::cin >> selection;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                if (selection < 1 || selection > (int)filteredItems.size()) {
                    typewriter("Invalid selection.\n");
                    break;
                }
                Item* itemToBuy = filteredItems[selection-1];
                int quantity;
                typewriter("Enter quantity to buy: ");
                std::cin >> quantity;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                player.buyItem(shop, player, itemToBuy, quantity);
                break;
            }
            case 3: {
                typewriter("Select category to sell: 1. Weapons 2. Armor 3. Potions 4. Accessories\nEnter number: ");
                std::string catChoice;
                std::getline(std::cin, catChoice);
                std::vector<Item*> filteredItems;
                for (int i = 0; i < player.getInventory().getNumOfItems(); i++) {
                    for (const auto& pair : player.getInventory().getTable()[i]) {
                        Item* item = pair.second;
                        bool show = false;

                        //You get the idea
                        if (catChoice == "1" && dynamic_cast<Weapon*>(item)) {
                            if ((playerClass == "Warrior" && (item->getName() == "Sword" || item->getName() == "Axes" || item->getName() == "Spears" || item->getName() == "Catapult")) ||
                                (playerClass == "Wizard" && (item->getName() == "Wand" || item->getName() == "Staff" || item->getName() == "Mouse Wanderer" || item->getName() == "Crystal Orb")) ||
                                (playerClass == "Assassin" && (item->getName() == "Knives" || item->getName() == "Bows" || item->getName() == "Darts" || item->getName() == "Stones")))
                                show = true;
                        } else if (catChoice == "2" && dynamic_cast<Armor*>(item)) {
                            if ((playerClass == "Warrior" && (item->getName() == "Plate Armor" || item->getName() == "Chainmail" || item->getName() == "Shield" || item->getName() == "Helm Of Valor")) ||
                                (playerClass == "Wizard" && (item->getName() == "Robes" || item->getName() == "Cloak Of Wisdom" || item->getName() == "Magic Barrier" || item->getName() == "Hat Of Insight")) ||
                                (playerClass == "Assassin" && (item->getName() == "Leather Armor" || item->getName() == "Shadow Suit" || item->getName() == "Silent Boots" || item->getName() == "Hood Of Shadows")))
                                show = true;
                        } else if (catChoice == "3" && dynamic_cast<Potion*>(item)) {
                            if ((playerClass == "Warrior" && (item->getName() == "Strength Potion" || item->getName() == "Healing Potion" || item->getName() == "Endurance Tonic" || item->getName() == "Rage Elixir")) ||
                                (playerClass == "Wizard" && (item->getName() == "Mana Elixir" || item->getName() == "Health Regen Potion" || item->getName() == "Arcane Shield" || item->getName() == "Energy Elixir")) ||
                                (playerClass == "Assassin" && (item->getName() == "Poison" || item->getName() == "Stealth Serum" || item->getName() == "Smoke Bomb" || item->getName() == "Shadow Oil")))
                                show = true;
                        } else if (catChoice == "4" && dynamic_cast<Accessory*>(item)) {
                            if ((playerClass == "Warrior" && (item->getName() == "Strength Amulet" || item->getName() == "Stamina Belt" || item->getName() == "Warriors Charm" || item->getName() == "Battle Gauntlets")) ||
                                (playerClass == "Wizard" && (item->getName() == "Wizards Ring" || item->getName() == "Orb Of Power" || item->getName() == "Necklace Of Spells" || item->getName() == "Mystic Bracelets")) ||
                                (playerClass == "Assassin" && (item->getName() == "Assassins Pendant" || item->getName() == "Cloak Of Evasion" || item->getName() == "Dagger Sheath" || item->getName() == "Gloves Of Dexterity")))
                                show = true;
                        }
                        if (show) filteredItems.push_back(item);
                    }
                }
                if (filteredItems.empty()) {
                    typewriter("No items in this category to sell.\n");
                    break;
                }
                for (size_t i = 0; i < filteredItems.size(); ++i) {
                    std::cout << (i+1) << ". ";
                    filteredItems[i]->display();
                }
                typewriter("Select item number to sell: ");
                int selection;
                std::cin >> selection;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                if (selection < 1 || selection > (int)filteredItems.size()) {
                    typewriter("Invalid selection.\n");
                    break;
                }
                Item* itemToSell = filteredItems[selection-1];
                int quantity;
                typewriter("Enter quantity to sell: ");
                std::cin >> quantity;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                player.sellItem(shop, itemToSell, quantity, player);
                break;
            }
            case 4:
                typewriter("Exiting the shop...\n");
                running = false;
                break;
            default:
                typewriter("Invalid option, please try again. \n");
                break;
        }
    }
    keepPlaying = false;
    musicThread.join();
}


///Function to manage the inventory
void manageInventory(mainCharacter& player) {
    std::atomic<bool> keepPlaying(true);
    std::thread musicThread(threadedMusicLoop, std::ref(keepPlaying), "Adventure RPG Essentials Music Pack/MP3/Cuts/11a Downtime.mp3");
    bool inInventory = true;
    if (std::cin.peek() == '\n') std::cin.ignore();
    while (inInventory) {
        typewriter("\n--- Inventory Menu ---\n1. Display All Items\n2. Display by Category\n3. Equip Item\n4. Use Item\n5. Exit Inventory\nChoose an option: ");
        std::string menuChoice;
        std::getline(std::cin, menuChoice);
        if (menuChoice == "1") {
            player.displayInventory();
        } else if (menuChoice == "2") {
            typewriter("Select category: 1. Weapons 2. Armor 3. Potions 4. Accessories\nEnter number: ");
            std::string catChoice;
            std::getline(std::cin, catChoice);
            if (catChoice == "1") {
                typewriter("--- Weapons ---\n");

                //Display all weapons in the inventory
                for (int i = 0; i < player.getInventory().getNumOfItems(); i++) {

                    //Iterate through the inventory table and display weapons
                    for (const auto& pair : player.getInventory().getTable()[i]) {

                        //Check if the item is a weapon
                        if (dynamic_cast<Weapon*>(pair.second)) pair.second->display();
                    }
                }

                //Display the equipped weapon
            } else if (catChoice == "2") {
                typewriter("--- Armor ---\n");

                //Display all armor in the inventory
                for (int i = 0; i < player.getInventory().getNumOfItems(); i++) {

                    //Iterate through the inventory table and display armor
                    for (const auto& pair : player.getInventory().getTable()[i]) {

                        //Check if the item is armor
                        if (dynamic_cast<Armor*>(pair.second)) pair.second->display();
                    }
                }

                //Display the equipped armor
            } else if (catChoice == "3") {
                typewriter("--- Potions ---\n");

                //Display all potions in the inventory
                for (int i = 0; i < player.getInventory().getNumOfItems(); i++) {

                    //Iterate through the inventory table and display potions
                    for (const auto& pair : player.getInventory().getTable()[i]) {

                        //Check if the item is a potion
                        if (dynamic_cast<Potion*>(pair.second)) pair.second->display();
                    }
                }

                //Same idea
            } else if (catChoice == "4") {
                typewriter("--- Accessories ---\n");
                for (int i = 0; i < player.getInventory().getNumOfItems(); i++) {
                    for (const auto& pair : player.getInventory().getTable()[i]) {
                        if (dynamic_cast<Accessory*>(pair.second)) pair.second->display();
                    }
                }
            } else {
                typewriter("Invalid category.\n");
            }
        } else if (menuChoice == "3") {
            typewriter("Enter the name of the item you want to equip: ");
            std::string itemName;
            std::getline(std::cin, itemName);
            Item* item = player.getInventory().findItem(itemName);
            if (item) {
                item->equip(&player);
            } else {
                typewriter("Item not found.\n");
            }
        } else if (menuChoice == "4") {
            typewriter("Enter the name of the item you want to use: ");
            std::string itemName;
            std::getline(std::cin, itemName);
            Item* item = player.getInventory().findItem(itemName);
            if (item) {
                player.useItem(item);
            } else {
                typewriter("Item not found.\n");
            }
        } else if (menuChoice == "5" || menuChoice == "exit") {
            inInventory = false;
            break;
        } else {
            typewriter("Invalid option.\n");
        }
    }
    keepPlaying = false;
    musicThread.join();
}


///Function to handle chat with NPCs
void chat() {
    std::atomic<bool> keepPlaying(true);
    std::thread musicThread(threadedMusicLoop, std::ref(keepPlaying), "Adventure RPG Essentials Music Pack/MP3/Cuts/10a Friendship and Love.mp3");
    bool chatting = true;

    //Display the chat menu
    while (chatting) {
        typewriter("Who would you like to talk to?\n0: Wanderer\n1: Merchant\nYour choice: ");
        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');     //Ignore the newline character left in the input buffer

        //Check if the choice is valid
        if (choice == 0) { WandererNPC npc; npc.runDialogue(0); chatting = false; }

        //Check if the choice is valid
        else if (choice == 1) { MerchantNPC npc; npc.runDialogue(0); chatting = false; }
        
        //Check if the choice is valid
        else { typewriter("Invalid selection.\n"); chatting = false; }
    }
    keepPlaying = false;
    musicThread.join();
}


int main() {

    sf::Music menuMusic;

    //Play menu music in a separate thread
    if (!menuMusic.openFromFile("Adventure RPG Essentials Music Pack/WAV/Cuts/01a Title Theme.wav")) {
        std::cerr << "Error: Could not load menu music file\n";
    } else {
        menuMusic.play();
    }

    typewriter("Hello Traveler!... Welcome to the land of Etheniel. Have you been here before?\n");
    int choice;
    typewriter("1. No (Play tutorial)\n2. Yes (Skip tutorial)\n\n");
    mainCharacter* hero = nullptr;  //Initialize hero to nullptr
    std::cin >> choice;
    switch (choice) {

        //If the player is new, play the tutorial
        case 1: {
            //Stop menu music and play tutorial music
            menuMusic.stop();
            sf::Music tutorialMusic;
            if (!tutorialMusic.openFromFile("Adventure RPG Essentials Music Pack/WAV/Cuts/03a World Map.wav")) {
                std::cerr << "Error: Could not load tutorial music file\n";
            } else {
                tutorialMusic.play();
            }

            //Display tutorial dialogue
            typewriter("First time visiting eh? I'm glad you're here...\nWe have many a monster roaming our lands that make us live in fear.\n");
            typewriter("You're big and strong. You look like you could deal with them. I see the banner of a foreign place on your pack.\nWhat are you?\n");
            hero = chooseCharacter();
            typewriter("Oh perfect! There's something killing the local cows and sheep. Let's go deal with it. \nOh you're new to this job? You've never fought a battle before? I'll show you the ropes.\n");
            typewriter("As you head into battle, you'll start with 5 points of stamina. You can attack, defend, heal, use a special, or flee the battle.\n");
            typewriter("Attacking uses 2 stamina and does damage to the enemy, defending uses 1 stamina and reduces incoming damage, healing restores 10 health and gains you 1 stamina, and your special uses 3 stamina and does something fun.\n");
            typewriter("Each turn, you also regain 1 stamina point. I think that's everything, off to battle you go! Good luck!\n");
            enterBattle(*hero);
            hero->setLevel(2);
            typewriter("You beat it! THANK YOU! You earned a few things from the battle. Let's check out the item you earned. It should be in your inventory.\n");
            typewriter("You'll want to equip your new weapon so you can do some more damage next time.\n");
            manageInventory(*hero);
            typewriter("Throughout the game, you'll be able visit a shop to purchase more items. If you ever need help, you can talk to someone to ask for it.\n");
            typewriter("Good luck on your journey and Etheniel thanks you!\n");
            //Stop tutorial music and resume menu music
            tutorialMusic.stop();
            menuMusic.play();
            break;
        }

        //If the player is returning, skip the tutorial
        case 2: {
            typewriter("Welcome back! I wish you the best of luck in your travels. Here is a little Gold to get you on your way.\n\n");
            hero = chooseCharacter();
            hero->setLevel(2);
            hero->setGold(50);
            break;
        }
    }

    //Check if the hero was created successfully
    if (!gameMap) {
        gameMap = std::make_unique<GameMap>();
    }

    //Start game with selected character
    gameMap->start(*hero);

    int choice1;

    bool running = true;

    //Main game loop
    while (running) {
        if (menuMusic.getStatus() == sf::SoundSource::Status::Stopped) menuMusic.play();
        typewriter("1. Explore the World\n2. Enter Battle\n3. Manage Inventory\n4. Enter Shop\n5. Talk to Someone\n6. Quit Game\n");
        std::cin >> choice1;

        switch (choice1)
        {
        case 1:
            menuMusic.stop();
            returnToOverworld(*hero);
            menuMusic.play();
            break;
        case 2:
            menuMusic.stop();
            enterBattle(*hero);
            menuMusic.play();
            break;
        case 3:
            menuMusic.stop();
            manageInventory(*hero);
            menuMusic.play();
            break;
        case 4:
            menuMusic.stop();
            enterShop(*hero);
            menuMusic.play();
            break;
        case 5:
            menuMusic.stop();
            chat();
            menuMusic.play();
            break;
        case 6:
            typewriter("Quitting the game...\n");
            running = false;
            break;
        default:
            typewriter("Invalid option, please try again.\n");
            break;
        }
    }
    menuMusic.stop();
    delete hero;
    return 0;
}