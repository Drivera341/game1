#ifndef SHOP_H
#define SHOP_H

#include <iostream>
#include <string>
#include <list>
#include "inventory.h"

class mainCharacter;  //Forward declaration

class ItemNode
{
public:

    //Node structure for linked list
    Item* item;
    //Pointer to the next node
    ItemNode* next;
    //Constructor
    ItemNode(Item* item) : item(item), next(nullptr) {}
};

class Shop
{
private:
    ItemNode* head;

public:
    std::list<Item*> shopItems;

    Shop() : head(nullptr) {}

    //Destructor to clean up the linked list
    void addItem(Item* item);

    void populateShop();  //Populates shopItems list.
    
    void displayMenu();

    bool canAfford(float playerGold, Item* item, const mainCharacter& player) const;
    bool buyItem(float& playerGold, Item* item, int quantity, mainCharacter& player);
    bool sellItem(float& playerGold, Item* item, int quantity, mainCharacter& player);
    void displayItems(mainCharacter& player);

    Item* selectItem();

    void addItemsFromInventory(const Inventory& inventory);
};

#endif
