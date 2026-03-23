# 🛡️ Text-Based RPG Engine

A modular, extensible C++ text-based RPG framework featuring character classes, turn-based combat, inventory and shop systems, and dynamic NPC dialogues. Perfect for learning game architecture or serving as a starter codebase for more complex RPGs.

---

## 📋 Table of Contents

1. [Features](#-features)  
2. [Prerequisites](#-prerequisites)  
3. [Installation & Build](#-installation--build)  
4. [Usage](#%EF%B8%8F-usage)  
5. [Project Structure](#-project-structure)  
6. [Modules Overview](#%EF%B8%8F-modules-overview)  
7. [Extending & Customization](#-extending--customization)  
8. [Future Enhancements](#%EF%B8%8F-future-enhancements)  
9. [Contributing](#-contributing)  
10. [License](#-license)

---

## 🌟 Features

- **Playable Classes**: Warrior, Wizard, Assassin, each with unique stats and abilities.  
- **Turn-Based Combat**: Stamina-based actions (attack, defend, heal, special, flee).  
- **Battle Narration**: Context-sensitive dialogue adapting to health thresholds and character/enemy types.  
- **Enemy AI**: Randomized behaviors for Ogre, Chimera, Giant with loot drops and flee logic.  
- **Inventory System**: Hash-based storage of Weapon, Potion, Armor, Accessory.  
- **Shop Mechanics**: Buy/sell items with class-specific pricing and stock management.  
- **NPC Dialogue**: Branching conversations via `DialogueNode` and `TalkingNPC`.  
- **Typewriter Effect**: Immersive text output with configurable speed.  
- **Modular Design**: Separate headers and sources for each subsystem.

---

## 🔧 Prerequisites

- Compiler supporting C++17 (e.g., `g++`, `clang++`)  
- A POSIX-compatible terminal (Linux, macOS) or Windows with MinGW/Cygwin  
- `make` or custom build system (CMake optional)

---

## 🚀 Installation & Build

```bash
# Clone repository
git clone https://github.com/yourusername/Game.git
cd text-rpg-engine

# Using g++ directly
g++ -std=c++17 main.cpp battleDialogue.cpp character.cpp dialogue.cpp inventory.cpp mainCharacter.cpp shop.cpp typewriter.cpp villainCharacter.cpp GameMap.cpp Location.cpp -o game -I/opt/homebrew/include -L/opt/homebrew/lib -lsfml-audio -lsfml-system

# (Optional) Using CMake
mkdir build && cd build
cmake .. && make
```

---

## ▶️ Usage

```bash
./Game
```

1. **Character Selection**  
   Choose and name your class (Warrior/Wizard/Assassin).

2. **Game Menu**  
   - Return to game (overworld placeholder)  
   - Enter battle  
   - Manage inventory  
   - Enter shop  
   - Talk to NPCs  
   - Quit game

3. **Battles**  
   Use stamina wisely; watch health to trigger special narratives.

4. **Inventory & Shop**  
   View, equip, buy, and sell items.

5. **NPC Conversations**  
   Chat with Wanderer or Merchant for lore and tips.

---

## 📂 Project Structure

```
├── CMakeLists.txt           # Build configuration (optional)
├── main.cpp                 # Entry point & game loop
├── character.h/.cpp         # Base character logic
├── mainCharacter.h/.cpp     # Player-specific logic
├── villainCharacter.h/.cpp  # Enemy AI & loot
├── dialogue.h/.cpp          # NPC dialogue trees
├── battleDialogue.h/.cpp    # Battle narration logic
├── inventory.h/.cpp         # Item & inventory management
├── shop.h/.cpp              # Shop transactions & UI
├── typewriter.h/.cpp        # Typewriter effect output
├── GameMap.h/.cpp           # Integrates a coordinate map system to the game
└── README.md                # This file
```

---

## 🛠️ Modules Overview

### 1. Character System

- `baseCharacter`: Core stats and methods (`displayStats()`, `takeDamage()`)  
- `mainCharacter`: Player-specific actions and inventory interface  
- `enemyCharacter`: Abstract enemy class with `performAction()` and `dropLoot()` methods

### 2. Combat & Narrative

- `battle()`: Controls turn loop, checks flee/defeat  
- `BattleDialogue::displayBattleNarrative()`: Prints context-aware descriptions

### 3. Inventory & Shop

- `Inventory`: Fixed-size hash table for items, insertion/removal, print  
- `Shop`: Linked-list and vector storage for shop stock; buy/sell logic

### 4. Dialogue System

- `DialogueNode`: NPC lines, player options, next node indices  
- `TalkingNPC`: Manages a tree of `DialogueNode` instances and recursive dialogue

### 5. Utility

- `typewriter()`: Prints text with delay for atmosphere

---

## 🤩 Extending & Customization

- **New Classes/Enemies**: Inherit from `mainCharacter` or `enemyCharacter`; override stats and behaviors  
- **Dialogue Trees**: Add new `TalkingNPC` subclasses; define `DialogueNode`s in constructor  
- **Item Types**: Implement `getPrice()` logic in new `Item` derivatives  
- **Build System**: Integrate with CMake or other build tools; modularize further

---

## ⚧️ Future Enhancements

- 🎮 Save/Load: Persist game state to disk  
- 📂 JSON/XML Config: Load items, enemies, and dialogues from data files  
- 📊 Logging & Debug: Verbose mode for tracing battle decisions  
- 🌐 Network Play: Turn-based multiplayer via sockets

---

## 🤝 Contributing

Contributions welcome! Please:

1. Fork the repo  
2. Create a feature branch  
   ```bash
   git checkout -b feature/YourFeature
   ```
3. Commit your changes  
   ```bash
   git commit -m "Add feature"
   ```
4. Push to your branch  
   ```bash
   git push origin feature/YourFeature
   ```
5. Open a Pull Request

Be sure to follow the Coding Style guidelines and write tests where applicable.

---

## 📄 License

Distributed under the MIT License. See [LICENSE](https://github.com/b3nk8/Game/blob/master/LICENSE.md) for details.

---

Happy coding and may your algorithmic roll be ever in your favor! 🎚

