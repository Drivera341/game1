#ifndef MAIN_CHARACTER_H
#define MAIN_CHARACTER_H

#include <iostream>
#include <list>
#include "character.h"
#include "shop.h"
#include "typewriter.h"
#include "inventory.h"

class Inventory;
class Shop;

class mainCharacter : public baseCharacter {
protected:
    int attackDamage;
    int level;
    float positionX;
    float positionY;
    std::string playerClass;
    float gold;

private:
    Inventory inventory;

    void attack(baseCharacter &enemy)
    {
        int realDamage = attackDamage;
        //Check if the enemy has armor
        if (equippedWeapon)
        {
            realDamage += equippedWeapon->getAttackBonus();     //Add weapon attack bonus
        }

        //Check if the enemy has armor
        typewriter(name + " attacks, dealing "); std::cout << realDamage; typewriter(" damage!\n");
        enemy.takeDamage(realDamage);   //Inflict damage to the enemy
        stamina -= 2;   //Reduce stamina
    }

    void defend() {
        int defenseBoost = 1;
        if (equippedArmor) {
            defenseBoost += equippedArmor->getDefenseBonus();
        }
        typewriter(name + " defends, reducing incoming damage by " + std::to_string(defenseBoost) + " points!\n");
        armor += defenseBoost;
        stamina -= 1;
    }

    void heal() {
        int healAmount = 10; // Example heal amount
        if (equippedPotion) {
            healAmount += equippedPotion->getHealingBonus();
        }
        health += healAmount;

        if (health > 100) {
            health = 100;
        }

        typewriter(name + " heals for " + std::to_string(healAmount) + " health! Current health: " + std::to_string(health) + "\n");
        stamina += 1;
    }

    void flee() {
        setFlee(true);
    }

    //Special ability to be completed
    void special() {
        typewriter(name + " uses a special ability!\n");
        stamina -= 3;
    }


//Function to equip an item by name
public:
    mainCharacter(std::string charName, int hp, int stam, int arm, int atkdmg, int lev, float posX, float posY, float startingGold)
        : baseCharacter(charName, hp, stam, arm), attackDamage(atkdmg), level(lev), positionX(posX), positionY(posY), gold(startingGold) {}

    Weapon* equippedWeapon = nullptr;
    Armor* equippedArmor = nullptr;
    Potion* equippedPotion = nullptr;
    Accessory* equippedAccessory = nullptr;

    void equipItemByName(const std::string& itemName);

    void setEquippedItem(Item* item) {

    }

    int getLevel() { return level; }
    void setLevel(int newLevel) { level = newLevel; }

    float& getGold() { return gold; }
    void setGold(float newGold) { gold = newGold; }

    Inventory& getInventory() { return inventory; }
    const Inventory& getInventory() const { return inventory; }


    //Function to add gold to the character
    void addHealth(int amount) {
        health += amount;
        if (health > 100) health = 100;
    }


    //Function to display the stats of the character
	void displayStats() const override
	{
		baseCharacter::displayStats();
        typewriter("Attack Damage: "); std::cout << attackDamage << "\n";
        typewriter("Level: "); std::cout << level << "\n";
        typewriter("Gold: "); std::cout << gold << "\n\n";
	}

    //Function to add an item to the inventory
    void addItemToInventory(Item* item) {
        inventory.insertItem(item->getName(), item);
    }


    //Function to remove an item from the inventory
    void removeItemFromInventory(Item* item) {
        inventory.removeItem(item->getName());
    }


    //Function to display the inventory
    void displayInventory() const;


    //Function to display the equipped items
    void buyItem(Shop& shop, mainCharacter& player, Item* itemToBuy, int quantity) {
        
        //Check if the item is available in the shop
        float totalCost = itemToBuy->getPrice(player) * quantity;

        //Check if the player has enough gold
        if (player.getGold() >= totalCost) {

            //Check if the shop can afford the item
            if (shop.buyItem(gold, itemToBuy, quantity, player)) {
                //Add the item to the player's inventory
                for (int i = 0; i < quantity; i++) {
                    //Check if the item is already in the inventory
                    player.addItemToInventory(itemToBuy);
                }
                player.setGold(player.getGold() - totalCost);
                typewriter("Transaction succesful.\n");
            }
        } else
        {
            typewriter("Not enough gold for this purchase.\n");
        }
    }

    void sellItem(Shop& shop, Item* itemToSell, int quantity, mainCharacter& player)
    {
        float& playerGold = player.getGold();
        if (shop.sellItem(playerGold, itemToSell, quantity, player))
        {
            for (int i = 0; i < quantity; i++)
            {
                removeItemFromInventory(itemToSell);
            }
            player.setGold(player.getGold() + itemToSell->getPrice(player) * quantity * 0.8);
            typewriter("Transaction successful.\n");
        } else {
            typewriter("Failed to sell items, try again.\n");
        }
    }

    int getLevel() const { return level; }
    int getArmor() const { return armor; }
    void setArmor(int value) { armor = value; }
    int getAttackDamage() const { return attackDamage; }
    int getStamina() { return stamina; }
    void setStamina(int value) { stamina = value; }
    void staminaAdd() { stamina += 1; }
    std::string getClass() const { return playerClass; }

    void performAction(baseCharacter &enemy) {
        int choice;
        typewriter("Choose an action:\n1. Attack\n2. Defend\n3. Heal\n4. Special\n5. Flee battle\n");
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            if (stamina >= 2)
            {
                attack(enemy);
            }
            else
            {
                typewriter("You dont have enough stamina to use your special, try something else!\n");
                performAction(enemy);
            }
            break;
        case 2:
            if (stamina >= 1)
            {
                defend();
            }
            else
            {
                typewriter("You dont have enough stamina to use your special, try something else!\n");
                performAction(enemy);
            }
            break;
        case 3:
            heal();
            break;
        case 4:
            if (stamina >= 3)
            {
                special();
            }
            else
            {
                typewriter("You dont have enough stamina to use your special, try something else!\n");
                performAction(enemy);
            }
            break;
        case 5:
            flee();
            break;
        default:
            typewriter("Invalid choice. Please try again.\n");
            performAction(enemy); // Re-prompt if invalid
        }
    }

    void useItem(Item* item);
};



/*Derived classes for different character types
Warrior class
Wizard class
Assassin class
These classes will inherit from mainCharacter and implement their own specific methods and attributes*/

class Warrior : public mainCharacter {
public:
    Warrior() : mainCharacter("", 100, 4, 2, 2, 1, 0.0f, 0.0f, 0) {
        playerClass = "Warrior";
        initializeWarrior();
    }
    void initializeWarrior() {
        typewriter("What's your name? ");
        std::cin.ignore();
        std::getline(std::cin, name);
        health = 100;
        stamina = 4;
        armor = 2;
        attackDamage = 2;
        level = 1;
        positionX = 0.0f;
        positionY = 0.0f;
        typewriter("Warrior " + name + " has been created!\n");
        displayStats();
    }
};

class Wizard : public mainCharacter {
public:
    Wizard() : mainCharacter("", 100, 4, 0, 1, 1, 0.0f, 0.0f, 0) {
        playerClass = "Wizard";
        initializeWizard();
    }
    void initializeWizard() {
        typewriter("What's your name? ");
        std::cin.ignore();
        std::getline(std::cin, name);
        health = 100;
        stamina = 4;
        armor = 0;
        attackDamage = 1;
        level = 1;
        positionX = 0.0f;
        positionY = 0.0f;
        typewriter("Wizard " + name + " has been created!\n");
        displayStats();
    }
};

class Assassin : public mainCharacter {
public:
    Assassin() : mainCharacter("", 90, 5, 1, 3, 1, 0.0f, 0.0f, 0) {
        playerClass = "Assassin";
        initializeAssassin();
    }
    void initializeAssassin() {
        typewriter("What's your name? ");
        std::cin.ignore();
        std::getline(std::cin, name);
        health = 90;
        stamina = 5;
        armor = 1;
        attackDamage = 3;
        level = 1;
        positionX = 0.0f;
        positionY = 0.0f;
        typewriter("Assassin " + name + " has been created!\n");
        displayStats();
    }
};

#endif
