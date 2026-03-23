#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <list>
#include <vector>
#include <string>

class mainCharacter;  //Forward declaration

class Item {
public:
    std::string name;
    int quantity;
    float weight;
    int maxQuantity;
    float basePrice;
    bool equipped = false;

    Item(const std::string& n, int q, float w, int maxQ, float price, bool eq)
        : name(n), quantity(q), weight(w), maxQuantity(maxQ), basePrice(price), equipped(eq)
    {}

    //Destructors
    virtual void display() const;
    virtual std::string getName() const { return name; }
    virtual float getPrice(const mainCharacter& player) const = 0;
    virtual void equip(mainCharacter* player) = 0;
    virtual void unequip();
    virtual int getAttackBonus() { return 0; }
    virtual int getDefenseBonus() { return 0; }
    virtual int getHealingBonus() { return 0; }
    virtual bool isHealingItem() { return false; }
    virtual void use(mainCharacter* player) {
        std::cout << "Using item: " << name << "\n";
    }
};


//Derived classes for different item types

//Derived class for weapons
class Weapon : public Item {
public:
    int attackDamage;
    Weapon(const std::string& n, int q, float w, int maxQ, float price, bool eq, int attack)
        : Item(n, q, w, maxQ, price, eq), attackDamage(attack)
    {}
    void display() const override;
    float getPrice(const mainCharacter& player) const override;
    int getAttackBonus() override {
        return attackDamage;
    }
    void equip(mainCharacter* player) override;
};

//Derived class for potions
class Potion : public Item {
public:
    int healingAmount;
    Potion(const std::string& n, int q, float w, int maxQ, float price, bool eq, int healing)
        : Item(n, q, w, maxQ, price, eq), healingAmount(healing)
    {}
    void display() const override;
    float getPrice(const mainCharacter& player) const override;
    bool isHealingItem() override {
        return true;
    }
    int getHealingBonus() override {
        return healingAmount;
    }
    void equip(mainCharacter* player) override;
};

//Derived class for accessories
class Accessory : public Item {
public:
    int specialThing;
    Accessory(const std::string& n, int q, float w, int maxQ, float price, bool eq, int special)
        : Item(n, q, w, maxQ, price, eq), specialThing(special)
    {}
    void display() const override;
    float getPrice(const mainCharacter& player) const override;
    void equip(mainCharacter* player) override;
};

//Derived class for armor
class Armor : public Item {
public:
    int defense;
    Armor(const std::string& n, int q, float w, int maxQ, float price, bool eq, int def)
        : Item(n, q, w, maxQ, price, eq), defense(def)
    {}
    void display() const override;
    float getPrice(const mainCharacter& player) const override;
    int getDefenseBonus() override {
        return defense;
    }
    void equip(mainCharacter* player) override;
};



//Inventory class
class Inventory {
private:
    static const int numOfItems = 48;
    //Hash table to store items
    std::list<std::pair<std::string, Item*>> table[numOfItems];
    //Predefined items
    std::vector<Item*> predefinedItems;

public:
    bool isEmpty() const;
    //Constructorz
    size_t hashFunction(const std::string& key) const;
    void insertItem(const std::string& key, Item* value);
    void removeItem(const std::string& key);
    void printInventory(const mainCharacter& player) const;
    void initializePredefinedItems();
    const std::list<std::pair<std::string, Item*>>* getTable() const { return table; }
    int getNumOfItems() const { return numOfItems; }
    Item* findItem(const std::string& itemName) const;
};

#endif
//Inventory.h

/*int Inventory::hashFunction(const std::string& key)
{
    return key % numOfItems;
}*/


/*class Inventory {
private:
    std::unordered_map<std::string, Item> items;
    float maxWeight;
    float currentWeight;

public:
    Inventory(float maxW) : maxWeight(maxW), currentWeight(0) {}

    bool addItem(std::string name, float weight, int maxQuantity, int quantity = 1) 
    {
        if (currentWeight + (weight * quantity) > maxWeight) 
        {
            typewriter("Inventory full! Cannot add "); 
            std::cout << name; 
            typewriter(".\nPlease drop another item if you still want to add this one");
            return false;
        }

        if (items.find(name) != items.end()) 
        {
            if (items[name].quantity + quantity > items[name].maxQuantity) 
            {
                typewriter("Cannot carry more than ");
                std::cout << items[name].maxQuantity;
                typewriter(" of ");
                std::cout << name;
                typewriter(".\n");

                return false;
            }
            items[name].quantity += quantity;
        }
        else 
        {
            items[name] = Item(name, quantity, weight, maxQuantity);
        }

        currentWeight += weight * quantity;
        return true;
    }

    bool removeItem(std::string name, int quantity = 1) 
    {
        if (items.find(name) == items.end() || items[name].quantity < quantity) 
        {
            typewriter("Not enough "); 
            std::cout << name;
            typewriter(" to remove.\n");

            return false;
        }

        items[name].quantity -= quantity;
        currentWeight -= items[name].weight * quantity;

        if (items[name].quantity == 0) 
        {
            items.erase(name);
        }
        return true;
    }

    void displayInventory() 
    {
        typewriter("Current Weight: "); 
        std::cout << currentWeight;
        typewriter("/");
        std::cout << maxWeight << "\n";

        for (const auto& pair : items) 
        {
            pair.second.display();  //Use the display method of Item class
        }
    }
};
*/
/* syntax for adding and removing stuff

    inv.addItem("Health Potion", 1.5, 5, 3);
    inv.addItem("Sword", 10.0, 1, 1);
    inv.addItem("Shield", 8.0, 1, 1);
    inv.displayInventory();

    inv.removeItem("Health Potion", 2);
    inv.displayInventory();

    return 0;
*/

