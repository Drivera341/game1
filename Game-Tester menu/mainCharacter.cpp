#include "mainCharacter.h"
#include "typewriter.h"

void mainCharacter::displayInventory() const
{
    typewriter(name + "'s Inventory:\n");
    for (int i = 0; i < getInventory().getNumOfItems(); i++)
    {
        //Access each bucket in the table
        const std::list<std::pair<std::string, Item*>>* table = getInventory().getTable();
        //Use pointer arithmetic to access the list of items
        auto it = table + i;

        //Iterate through the list of items in the current bucket
        for (const auto& pair : *it)
        {
            pair.second->display();
        }
    }
}


//Add an item to the inventory
void mainCharacter::equipItemByName(const std::string& itemName) {
    Item* item = inventory.findItem(itemName);

    if (item) {
        item->equip(this);
    }
    else {
        std::cout << "Item not found in inventory.\n";
    }
}

void mainCharacter::useItem(Item* item) {
    if (item) {
        item->use(this);
        removeItemFromInventory(item);
    } else {
        typewriter("Item not found or cannot be used.\n");
    }
}