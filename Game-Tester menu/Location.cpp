#include "Location.h"
#include <iostream>

Location::Location(std::string name, std::string desc)
    : name(name), description(desc) {
}

void Location::connect(std::string direction, std::shared_ptr<Location> location) {
    exits[direction] = location;
}

void Location::enter() {
    std::cout << "\n=== " << name << " ===\n"
        << description << "\n\nExits: ";

    for (const auto& exit : exits) {
        std::cout << exit.first << " ";
    }
    std::cout << "\n";
}

std::shared_ptr<Location> Location::getExit(std::string direction) {
    return exits.count(direction) ? exits[direction] : nullptr;
}