#include "inventory.h"
#include "mainCharacter.h"
#include <iostream>
#include <algorithm>

//Display function for base Item class
void Item::display() const {
    std::cout << name << " (x" << quantity << ") - " << weight << " lbs each\n";
    std::cout << "Base Price: " << basePrice << " gold\n";
}

Item* Inventory::findItem(const std::string& itemName) const {
    for (int i = 0; i < numOfItems; i++) {
        for (const auto& pair : table[i]) {
            if (pair.first == itemName) {
                return pair.second; //Return pointer to the item
            }
        }
    }
    return nullptr; //Item not found
}

//Equip an item
void Weapon::equip(mainCharacter* player) {
    if (!equipped) {
        player->equippedWeapon = this;
        equipped = true;
        cout << "Equipped weapon: " << name << "!\n";
    } else {
        std::cout << name << " is already equipped!\n";
    }
}

void Armor::equip(mainCharacter* player) {
    if (!equipped) {
        player->equippedArmor = this;
        equipped = true;
        std::cout << "Equipped armor: " << name << "!\n";
    }
    else {
        std::cout << name << " is already equipped!\n";
    }
}

void Potion::equip(mainCharacter* player) {
    if (!equipped) {
        player->equippedPotion = this;
        equipped = true;
        std::cout << "Equipped potion: " << name << "!\n";
    }
    else {
        std::cout << name << " is already equipped!\n";
    }
}

void Accessory::equip(mainCharacter* player) {
    if (!equipped) {
        player->equippedAccessory = this;
        equipped = true;
        std::cout << "Equipped potion: " << name << "!\n";
    }
    else {
        std::cout << name << " is already equipped!\n";
    }
}

//Unequip an item
void Item::unequip() {
    if (equipped) {
        std::cout << "Unequipped " << name << "!\n";
        equipped = false;
    }
}

//Weapon functions
void Weapon::display() const {
    Item::display();
    std::cout << "Attack Damage: " << attackDamage << "\n";
}

//Calculate price
float Weapon::getPrice(const mainCharacter& player) const {
    return basePrice;
}

//Potion functions
void Potion::display() const {
    Item::display();
    std::cout << "Healing Amount: " << healingAmount << " health\n";
}

//Calculate price for potions
float Potion::getPrice(const mainCharacter& player) const {
    if (player.getClass() == "Wizard")
    {
        return basePrice;
    }
    else if (player.getClass() == "Warrior")
    {
        return basePrice * 1.4;
    }
    else if (player.getClass() == "Assassin")
    {
        return basePrice * 1.2;
    }
    return basePrice; //Default price if class doesn't match
}

//Accessory functions
void Accessory::display() const {
    Item::display();
    std::cout << "Special Bonus: " << specialThing << "\n";
}

//Calculate price for accessories
float Accessory::getPrice(const mainCharacter& player) const {
    if (player.getClass() == "Assassin")
    {
        return basePrice;
    }
    else if (player.getClass() == "Wizard")
    {
        return basePrice * 1.4;
    }
    else if (player.getClass() == "Warrior")
    {
        return basePrice * 1.2;
    }
    return basePrice; //Default price if class doesn't match
}

//Armor functions
void Armor::display() const {
    Item::display();
    std::cout << "Defense: " << defense << "\n";
}

//Calculate price for armor
float Armor::getPrice(const mainCharacter& player) const {
    if (player.getClass() == "Warrior")
    {
        return basePrice;
    }
    else if (player.getClass() == "Assassin")
    {
        return basePrice * 1.4;
    }
    else if (player.getClass() == "Wizard")
    {
        return basePrice * 1.2;
    }
    return basePrice; //Default price if class doesn't match
}

//Inventory functions
size_t Inventory::hashFunction(const std::string& key) const {
    size_t hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % numOfItems;
    }
    return hash;
}

//Check if inventory is empty
void Inventory::insertItem(const std::string& key, Item* value) {

    //Check if the item already exists
    size_t hashValue = hashFunction(key);

    //Check if the item already exists in the inventory
    std::cout << "Inserting item : " << key << " at index " << hashValue << std::endl;
    auto& cell = table[hashValue];

    //Iterate through the list to check if the item already exists
    for (auto& pair : cell) {
        if (pair.first == key) {
            pair.second = value;
            std::cout << "Item updated: " << key << std::endl;
            return;
        }
    }

    //If the item doesn't exist, add it to the list
    cell.emplace_back(key, value);
    std::cout << "Item added.\n";
}


//Remove an item from the inventory
void Inventory::removeItem(const std::string& key) {
    size_t hashValue = hashFunction(key);
    auto& cell = table[hashValue];

    //Iterate through the list to find the item
    for (auto it = cell.begin(); it != cell.end(); ++it) {
        if (it->first == key) {
            cell.erase(it);
            typewriter("Item removed\n");
            return;
        }
    }
    typewriter("Item not found\n");
}


//Print the inventory
void Inventory::printInventory(const mainCharacter& player) const {
   
    bool isEmpty = true;

    //Iterate through the inventory table
    for (int i = 0; i < numOfItems; ++i) {
        if (table[i].empty()) {
            continue;
        }

        //Print the items in the current bucket
        for (const auto& pair : table[i]) {
            typewriter(" --> "); std::cout << pair.second->getName();
            typewriter(" ("); std::cout << pair.second->getPrice(player);
            typewriter(" gold)\n");
            bool isEmpty = false;
        }
        cout << endl;
    }

    if (bool isEmpty=true)
    {
        typewriter("Your inventory is empty.\n");
    }
}


//Initialize predefined items (Following SHOP INVENTORY Table)
void Inventory::initializePredefinedItems() {
    //Warrior Accessories
    insertItem("Strength Amulet", new Accessory("Strength Amulet", 1, 0.5, 1, 50, false, 10));
    insertItem("Stamina Belt", new Accessory("Stamina Belt", 1, 0.7, 1, 60, false, 15));
    insertItem("Warriors Charm", new Accessory("Warriors Charm", 1, 0.6, 1, 55, false, 12));
    insertItem("Battle Gauntlets", new Accessory("Battle Gauntlets", 1, 0.8, 1, 70, false, 18));

    //Warrior Armor
    insertItem("Plate Armor", new Armor("Plate Armor", 1, 15.0, 1, 200, false, 50));
    insertItem("Chainmail", new Armor("Chainmail", 1, 10.0, 1, 150, false, 35));
    insertItem("Shield", new Armor("Shield", 1, 8.0, 1, 100, false, 25));
    insertItem("Helm Of Valor", new Armor("Helm Of Valor", 1, 5.0, 1, 80, false, 20));

    //Warrior Potions
    insertItem("Strength Potion", new Potion("Strength Potion", 1, 0.5, 3, 30, false, 20));
    insertItem("Healing Potion", new Potion("Healing Potion", 1, 0.3, 3, 25, false, 50));
    insertItem("Endurance Tonic", new Potion("Endurance Tonic", 1, 0.4, 3, 35, false, 15));
    insertItem("Rage Elixir", new Potion("Rage Elixir", 1, 0.6, 3, 40, false, 30));

    //Warrior Weapons
    insertItem("Sword", new Weapon("Sword", 1, 5.0, 1, 100, false, 40));
    insertItem("Axes", new Weapon("Axes", 1, 6.0, 1, 120, false, 45));
    insertItem("Spears", new Weapon("Spears", 1, 4.5, 1, 110, false, 42));
    insertItem("Catapult", new Weapon("Catapult", 1, 20.0, 1, 500, false, 80));

    //Wizard Accessories
    insertItem("Wizards Ring", new Accessory("Wizards Ring", 1, 0.4, 1, 50, false, 10));
    insertItem("Orb Of Power", new Accessory("Orb Of Power", 1, 0.5, 1, 65, false, 14));
    insertItem("Necklace Of Spells", new Accessory("Necklace Of Spells", 1, 0.6, 1, 55, false, 12));
    insertItem("Mystic Bracelets", new Accessory("Mystic Bracelets", 1, 0.7, 1, 70, false, 18));

    //Wizard Armor
    insertItem("Robes", new Armor("Robes", 1, 5.0, 1, 100, false, 20));
    insertItem("Cloak Of Wisdom", new Armor("Cloak Of Wisdom", 1, 6.0, 1, 120, false, 25));
    insertItem("Magic Barrier", new Armor("Magic Barrier", 1, 7.0, 1, 150, false, 30));
    insertItem("Hat Of Insight", new Armor("Hat Of Insight", 1, 3.0, 1, 90, false, 15));

    //Wizard Potions
    insertItem("Mana Elixir", new Potion("Mana Elixir", 1, 0.5, 3, 35, false, 30));
    insertItem("Health Regen Potion", new Potion("Health Regen Potion", 1, 0.3, 3, 30, false, 40));
    insertItem("Arcane Shield", new Potion("Arcane Shield", 1, 0.4, 3, 45, false, 25));
    insertItem("Energy Elixir", new Potion("Energy Elixir", 1, 0.6, 3, 50, false, 35));

    //Wizard Weapons
    insertItem("Wand", new Weapon("Wand", 1, 3.0, 1, 80, false, 30));
    insertItem("Staff", new Weapon("Staff", 1, 5.5, 1, 120, false, 45));
    insertItem("Mouse Wanderer", new Weapon("Mouse Wanderer", 1, 2.5, 1, 90, false, 25));
    insertItem("Crystal Orb", new Weapon("Crystal Orb", 1, 4.0, 1, 110, false, 35));

    //Assassin Accessories
    insertItem("Assassins Pendant", new Accessory("Assassins Pendant", 1, 0.4, 1, 50, false, 10));
    insertItem("Cloak Of Evasion", new Accessory("Cloak Of Evasion", 1, 0.5, 1, 65, false, 14));
    insertItem("Dagger Sheath", new Accessory("Dagger Sheath", 1, 0.6, 1, 55, false, 12));
    insertItem("Gloves Of Dexterity", new Accessory("Gloves Of Dexterity", 1, 0.7, 1, 70, false, 18));

    //Assassin Armor
    insertItem("Leather Armor", new Armor("Leather Armor", 1, 8.0, 1, 140, false, 30));
    insertItem("Shadow Suit", new Armor("Shadow Suit", 1, 6.5, 1, 120, false, 25));
    insertItem("Silent Boots", new Armor("Silent Boots", 1, 3.5, 1, 100, false, 20));
    insertItem("Hood Of Shadows", new Armor("Hood Of Shadows", 1, 4.0, 1, 110, false, 22));

    //Assassin Potions
    insertItem("Poison", new Potion("Poison", 1, 0.5, 3, 35, false, 30));
    insertItem("Stealth Serum", new Potion("Stealth Serum", 1, 0.3, 3, 30, false, 40));
    insertItem("Smoke Bomb", new Potion("Smoke Bomb", 1, 0.4, 3, 45, false, 25));
    insertItem("Shadow Oil", new Potion("Shadow Oil", 1, 0.6, 3, 50, false, 35));

    //Assassin Weapons
    insertItem("Knives", new Weapon("Knives", 1, 3.0, 1, 80, false, 30));
    insertItem("Bows", new Weapon("Bows", 1, 5.5, 1, 120, false, 45));
    insertItem("Darts", new Weapon("Darts", 1, 2.5, 1, 90, false, 25));
    insertItem("Stones", new Weapon("Stones", 1, 4.0, 1, 110, false, 35));
}
