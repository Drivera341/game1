#pragma once
#include "Location.h"
#include <unordered_map>
class mainCharacter;

//Forward declaration of mainCharacter class
class GameMap {
private:
    //A pointer to the current location
    std::shared_ptr<Location> currentLocation;
    //Current location of the player
    std::unordered_map<std::string, std::shared_ptr<Location>> locations;

    //Function to get the opposite direction
    void initializeWorld();

public:
    GameMap();

    //Function to start the game map
    void start(mainCharacter& player);

    //Function to move the player in the specified direction
    bool move(std::string direction);

};