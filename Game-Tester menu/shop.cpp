#include "shop.h"
#include "typewriter.h"
#include "mainCharacter.h"
#include <iostream>
#include <iterator>
#include <algorithm>

void Shop::addItem(Item* item) {
    ItemNode* newNode = new ItemNode(item);
    newNode->next = head;
    head = newNode;
}

void Shop::populateShop() {
    // Populate shopItems with all items found in the inventory system
    // Warrior Accessories
    shopItems.push_back(new Accessory("Strength Amulet", 1, 0.5f, 1, 50, false, 10));
    shopItems.push_back(new Accessory("Stamina Belt", 1, 0.7f, 1, 60, false, 15));
    shopItems.push_back(new Accessory("Warriors Charm", 1, 0.6f, 1, 55, false, 12));
    shopItems.push_back(new Accessory("Battle Gauntlets", 1, 0.8f, 1, 70, false, 18));
    // Warrior Armor
    shopItems.push_back(new Armor("Plate Armor", 1, 15.0f, 1, 200, false, 50));
    shopItems.push_back(new Armor("Chainmail", 1, 10.0f, 1, 150, false, 35));
    shopItems.push_back(new Armor("Shield", 1, 8.0f, 1, 100, false, 25));
    shopItems.push_back(new Armor("Helm Of Valor", 1, 5.0f, 1, 80, false, 20));
    // Warrior Potions
    shopItems.push_back(new Potion("Strength Potion", 1, 0.5f, 3, 30, false, 20));
    shopItems.push_back(new Potion("Healing Potion", 1, 0.3f, 3, 25, false, 50));
    shopItems.push_back(new Potion("Endurance Tonic", 1, 0.4f, 3, 35, false, 15));
    shopItems.push_back(new Potion("Rage Elixir", 1, 0.6f, 3, 40, false, 30));
    // Warrior Weapons
    shopItems.push_back(new Weapon("Sword", 1, 5.0f, 1, 100, false, 40));
    shopItems.push_back(new Weapon("Axes", 1, 6.0f, 1, 120, false, 45));
    shopItems.push_back(new Weapon("Spears", 1, 4.5f, 1, 110, false, 42));
    shopItems.push_back(new Weapon("Catapult", 1, 20.0f, 1, 500, false, 80));
    // Wizard Accessories
    shopItems.push_back(new Accessory("Wizards Ring", 1, 0.4f, 1, 50, false, 10));
    shopItems.push_back(new Accessory("Orb Of Power", 1, 0.5f, 1, 65, false, 14));
    shopItems.push_back(new Accessory("Necklace Of Spells", 1, 0.6f, 1, 55, false, 12));
    shopItems.push_back(new Accessory("Mystic Bracelets", 1, 0.7f, 1, 70, false, 18));
    // Wizard Armor
    shopItems.push_back(new Armor("Robes", 1, 5.0f, 1, 100, false, 20));
    shopItems.push_back(new Armor("Cloak Of Wisdom", 1, 6.0f, 1, 120, false, 25));
    shopItems.push_back(new Armor("Magic Barrier", 1, 7.0f, 1, 150, false, 30));
    shopItems.push_back(new Armor("Hat Of Insight", 1, 3.0f, 1, 90, false, 15));
    // Wizard Potions
    shopItems.push_back(new Potion("Mana Elixir", 1, 0.5f, 3, 35, false, 30));
    shopItems.push_back(new Potion("Health Regen Potion", 1, 0.3f, 3, 30, false, 40));
    shopItems.push_back(new Potion("Arcane Shield", 1, 0.4f, 3, 45, false, 25));
    shopItems.push_back(new Potion("Energy Elixir", 1, 0.6f, 3, 50, false, 35));
    // Wizard Weapons
    shopItems.push_back(new Weapon("Wand", 1, 3.0f, 1, 80, false, 30));
    shopItems.push_back(new Weapon("Staff", 1, 5.5f, 1, 120, false, 45));
    shopItems.push_back(new Weapon("Mouse Wanderer", 1, 2.5f, 1, 90, false, 25));
    shopItems.push_back(new Weapon("Crystal Orb", 1, 4.0f, 1, 110, false, 35));
    // Assassin Accessories
    shopItems.push_back(new Accessory("Assassins Pendant", 1, 0.4f, 1, 50, false, 10));
    shopItems.push_back(new Accessory("Cloak Of Evasion", 1, 0.5f, 1, 65, false, 14));
    shopItems.push_back(new Accessory("Dagger Sheath", 1, 0.6f, 1, 55, false, 12));
    shopItems.push_back(new Accessory("Gloves Of Dexterity", 1, 0.7f, 1, 70, false, 18));
    // Assassin Armor
    shopItems.push_back(new Armor("Leather Armor", 1, 8.0f, 1, 140, false, 30));
    shopItems.push_back(new Armor("Shadow Suit", 1, 6.5f, 1, 120, false, 25));
    shopItems.push_back(new Armor("Silent Boots", 1, 3.5f, 1, 100, false, 20));
    shopItems.push_back(new Armor("Hood Of Shadows", 1, 4.0f, 1, 110, false, 22));
    // Assassin Potions
    shopItems.push_back(new Potion("Poison", 1, 0.5f, 3, 35, false, 30));
    shopItems.push_back(new Potion("Stealth Serum", 1, 0.3f, 3, 30, false, 40));
    shopItems.push_back(new Potion("Smoke Bomb", 1, 0.4f, 3, 45, false, 25));
    shopItems.push_back(new Potion("Shadow Oil", 1, 0.6f, 3, 50, false, 35));
    // Assassin Weapons
    shopItems.push_back(new Weapon("Knives", 1, 3.0f, 1, 80, false, 30));
    shopItems.push_back(new Weapon("Bows", 1, 5.5f, 1, 120, false, 45));
    shopItems.push_back(new Weapon("Darts", 1, 2.5f, 1, 90, false, 25));
    shopItems.push_back(new Weapon("Stones", 1, 4.0f, 1, 110, false, 35));
}

//Function to display the shop menu
void Shop::displayMenu() {
    typewriter("1. View Items\n2. Buy Items\n3. Sell Items\n4. Exit Shop\nChoose an option: ");
}

//Function to check if the player can afford an item
bool Shop::canAfford(float playerGold, Item* item, const mainCharacter& player) const {
    return playerGold >= item->getPrice(player);
}

//Function to buy an item
bool Shop::buyItem(float& playerGold, Item* item, int quantity, mainCharacter& player) {
    if (quantity > item->quantity) {
        typewriter("Not enough stock for " + item->name + ".\n");
        return false;
    }

    /*Calculate the total cost
    Assuming item->getPrice(player) returns the price per unit
    and item->quantity is the available stock
    Assuming playerGold is the player's current gold*/
    
    float totalCost = item->getPrice(player) * quantity;
    if (canAfford(playerGold, item, player)) {
        playerGold -= totalCost;
        item->quantity -= quantity;
        typewriter("Bought " + std::to_string(quantity) + " of " + item->name + ".\n");
        return true;
    } else {
        typewriter("You don't have enough gold for this purchase.\n");
        return false;
    }
}


//Function to sell an item
bool Shop::sellItem(float& playerGold, Item* item, int quantity, mainCharacter& player) {
    if (quantity > item->quantity) {
        typewriter("You don't have enough of " + item->name + " to sell.\n");
        return false;
    }
    item->quantity -= quantity;
    typewriter("Sold " + std::to_string(quantity) + " of " + item->name + ".\n");
    return true;
}

//Function to display items in the shop
void Shop::displayItems(mainCharacter& player) {
    typewriter("Items available for purchase:\n");
    int i = 1;
    for (auto it = shopItems.begin(); it != shopItems.end(); it++) {
        std::cout << i++ << ". " << (*it)->getName() << " - " << (*it)->getPrice(player) << " gold\n";
    }
}

//Function to select an item from the shop
Item* Shop::selectItem() {
    int selection;
    std::cout << "Select an item to buy by entering the number: ";
    std::cin >> selection;
    auto it = shopItems.begin();
    std::advance(it, selection - 1);
    return *it;
}

//Function to add items from the inventory into the shop
void Shop::addItemsFromInventory(const Inventory& inventory) {
    //Placeholder: Implementation to add items from Inventory into the shop.
}
