#include <iostream>
#include "GameMap.h"

//Include the necessary headers
GameMap::GameMap() {
    initializeWorld();
    currentLocation = locations["village_square"];
}

//Function to get the opposite direction
std::string oppositeDir(std::string dir) {
    static const std::map<std::string, std::string> dirs = {
        {"north", "south"}, {"south", "north"},
        {"east", "west"}, {"west", "east"},
        {"up", "down"}, {"down", "up"}
    };
    return dirs.count(dir) ? dirs.at(dir) : "";
}

/*Function to start the game map
This function will be called when the player enters the map
It will display the current location and prompt the player for input
The player can enter a direction to move or type 'exit' to leave the map
The function will continue until the player chooses to exit*/

void GameMap::start(mainCharacter& player) {
    std::string input;
    currentLocation->enter();
    while (true) {
        std::cout << "\nWhere would you like to go? (type direction or 'exit' to leave map)\n> ";
        std::cin >> input;

        if (input == "exit" || input == "leave") {
            std::cout << "Leaving the map...\n";
            break;
        }

        if (!move(input)) {
            std::cout << "You can't go that way.\n";
        }
    }
}

//Function to move the player in the specified direction
bool GameMap::move(std::string direction) {
    auto newLocation = currentLocation->getExit(direction);
    if (newLocation) {
        currentLocation = newLocation;
        currentLocation->enter();
        return true;
    }
    std::cout << "You can't go that way!\n";
    return false;
}

//Function to initialize the world
void GameMap::initializeWorld() {
    //1-5: starting Town
    locations["village_square"] = std::make_shared<Location>("Village Square",
        "The central plaza with a stone fountain. Pathways lead in all directions.");
    locations["blacksmith"] = std::make_shared<Location>("Blacksmith's Forge",
        "The air smells of coal and iron. Weapons line the walls.");
    locations["tavern"] = std::make_shared<Location>("Rusty Tankard Tavern",
        "A rowdy inn filled with adventurers. The bartender polishes glasses.");
    locations["general_store"] = std::make_shared<Location>("General Store",
        "Barrels of supplies clutter the floor. A merchant eyes you curiously.");
    locations["mayor_house"] = std::make_shared<Location>("Mayor's Residence",
        "An ornate building with velvet curtains. Official decrees cover the walls.");

    //6-10: Farmlands
    locations["wheat_fields"] = std::make_shared<Location>("Golden Wheat Fields",
        "Endless rows of crops sway in the wind. Scarecrows stand guard.");
    locations["windmill"] = std::make_shared<Location>("Old Windmill",
        "The creaking mill turns slowly. Flour dust hangs in the air.");
    locations["farmhouse"] = std::make_shared<Location>("Farmhouse",
        "A cozy home with a smoking chimney. Chickens peck at the ground.");
    locations["orchard"] = std::make_shared<Location>("Apple Orchard",
        "Ripe fruit hangs from gnarled branches. Bees buzz between trees.");
    locations["river_dock"] = std::make_shared<Location>("River Dock",
        "Wooden planks bob on the water. Fishing nets lie in piles.");

    //11-15 Forest
    locations["forest_edge"] = std::make_shared<Location>("Forest Edge",
        "Sunlight filters through the canopy. Birds sing in the distance.");
    locations["mossy_grotto"] = std::make_shared<Location>("Mossy Grotto",
        "A damp cavern covered in glowing lichen. Water drips from stalactites.");
    locations["ancient_oak"] = std::make_shared<Location>("Ancient Oak",
        "A massive tree with carved runes. Its roots form a natural staircase.");
    locations["witch_hut"] = std::make_shared<Location>("Witch's Hut",
        "A crooked house on chicken legs. Smoke curls from the chimney.");
    locations["fairy_ring"] = std::make_shared<Location>("Fairy Ring",
        "Mushrooms glow in a perfect circle. The air hums with magic.");

    //16-20 mountains
    locations["mountain_pass"] = std::make_shared<Location>("Eagle's Pass",
        "A narrow trail along sheer cliffs. Hawks circle overhead.");
    locations["mining_camp"] = std::make_shared<Location>("Abandoned Mine",
        "Rusted tools litter the entrance. A cold wind blows from the tunnels.");
    locations["summit"] = std::make_shared<Location>("Mountain Summit",
        "Snow covers the peak. The entire valley is visible below.");
    locations["dragon_cave"] = std::make_shared<Location>("Dragon's Den",
        "The stench of sulfur fills the air. Piles of bones crunch underfoot.");
    locations["hermit_cave"] = std::make_shared<Location>("Hermit's Cave",
        "Scrolls and potions cover every surface. A bearded man mutters to himself.");

    //21-25: Coastal
    locations["beach"] = std::make_shared<Location>("Sandy Beach",
        "Warm waves lap at the shore. Seashells glint in the sunlight.");
    locations["lighthouse"] = std::make_shared<Location>("Lighthouse",
        "The beacon's light sweeps across the bay. Salt crusts the windows.");
    locations["shipwreck"] = std::make_shared<Location>("Shipwreck",
        "A broken hull half-buried in sand. Treasure might lie within.");
    locations["fishing_village"] = std::make_shared<Location>("Fishing Village",
        "Wooden huts on stilts. Nets dry in the breeze.");
    locations["coral_reef"] = std::make_shared<Location>("Coral Reef",
        "Colorful fish dart through the crystal-clear water.");

    //26-30 dungeons
    locations["catacombs"] = std::make_shared<Location>("Ancient Catacombs",
        "Bone-filled tunnels stretch endlessly. Torches flicker weakly.");
    locations["wizard_tower"] = std::make_shared<Location>("Arcane Spire",
        "A floating tower humming with energy. Books orbit the shelves.");
    locations["sunken_temple"] = std::make_shared<Location>("Sunken Temple",
        "Water drips from cracked ceilings. Strange murals cover the walls.");
    locations["bandit_camp"] = std::make_shared<Location>("Bandit Camp",
        "A makeshift fort of stolen goods. Rough laughter echoes from tents.");
    locations["crystal_cavern"] = std::make_shared<Location>("Crystal Cavern",
        "Geodes pulse with inner light. The ground shimmers with minerals.");


    locations["portal_clearing"] = std::make_shared<Location>("Portal Clearing",
        "A stone archway crackles with unstable energy. The air smells of ozone.");
    locations["sky_bridge"] = std::make_shared<Location>("Sky Bridge",
        "A transparent walkway over clouds. Distant winged creatures soar past.");

    //connect all areas (bidirectional)
    auto connect = [&](std::string a, std::string b, std::string dir) {
        locations[a]->connect(dir, locations[b]);
        locations[b]->connect(oppositeDir(dir), locations[a]);
        };

    //town connections
    connect("village_square", "blacksmith", "north");
    connect("village_square", "tavern", "east");
    connect("village_square", "general_store", "south");
    connect("village_square", "mayor_house", "west");
    connect("general_store", "wheat_fields", "south");

    //farmlands
    connect("wheat_fields", "windmill", "east");
    connect("wheat_fields", "farmhouse", "west");
    connect("windmill", "orchard", "north");
    connect("orchard", "river_dock", "east");

    //forest
    connect("river_dock", "forest_edge", "east");
    connect("forest_edge", "mossy_grotto", "north");
    connect("forest_edge", "ancient_oak", "east");
    connect("ancient_oak", "witch_hut", "south");
    connect("witch_hut", "fairy_ring", "west");

    //mountains
    connect("fairy_ring", "mountain_pass", "up");
    connect("mountain_pass", "mining_camp", "north");
    connect("mining_camp", "summit", "up");
    connect("summit", "dragon_cave", "east");
    connect("dragon_cave", "hermit_cave", "down");

    //coastal
    connect("river_dock", "beach", "south");
    connect("beach", "lighthouse", "west");
    connect("lighthouse", "shipwreck", "south");
    connect("shipwreck", "fishing_village", "east");
    connect("fishing_village", "coral_reef", "down");

    //dungeons
    connect("catacombs", "wizard_tower", "up");
    connect("wizard_tower", "sunken_temple", "east");
    connect("sunken_temple", "bandit_camp", "south");
    connect("bandit_camp", "crystal_cavern", "west");

    //Special
    connect("crystal_cavern", "portal_clearing", "up");
    connect("portal_clearing", "sky_bridge", "up");
}
