#pragma once
#include <string>
#include <map>
#include <memory>
#include <vector>

class Location {
private:
    std::string name;
    std::string description;
    std::map<std::string, std::shared_ptr<Location>> exits;

public:
    Location(std::string name, std::string desc);

    void connect(std::string direction, std::shared_ptr<Location> location);
    void enter();
    std::shared_ptr<Location> getExit(std::string direction);
};