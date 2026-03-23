#include "dialogue.h"
#include <limits>

//TalkingNPC Implementation
TalkingNPC::TalkingNPC(const std::string& name, int treeSize)
    : npcName(name)
{
    dialogueTree.resize(treeSize, nullptr);
}

TalkingNPC::~TalkingNPC() {
    //Clean up allocated dialogue nodes.
    for (DialogueNode* node : dialogueTree) {
        delete node;
    }
}

//Set a dialogue node at a specific index.
void TalkingNPC::setNode(int index, DialogueNode* node) {
    //Check if index is within bounds.
    if (index >= 0 && index < static_cast<int>(dialogueTree.size())) {
        dialogueTree[index] = node;
    }
}

//Get the NPC's name.
std::string TalkingNPC::getName() const {
    return npcName;
}

//Get the dialogue tree size.
void TalkingNPC::runDialogue(int nodeIndex) {
    //End conversation if invalid index or missing node.
    if (nodeIndex < 0 || nodeIndex >= static_cast<int>(dialogueTree.size()) || dialogueTree[nodeIndex] == nullptr) {
        std::cout << "The conversation has ended." << std::endl;
        return;
    }
    
    //Get the current dialogue node.
    DialogueNode* currentNode = dialogueTree[nodeIndex];
    
    //Print NPC's dialogue.
    std::cout << npcName << ": " << currentNode->npcLine << std::endl;
    
    //If there are no options, end conversation.
    if (currentNode->playerOptions.empty() || currentNode->nextIndices.empty()) {
        std::cout << "They have nothing more to say." << std::endl;
        return;
    }
    
    //Display player options.
    std::cout << currentNode->playerOptions << std::endl;
    std::cout << "Your choice: ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (choice < 0 || choice >= static_cast<int>(currentNode->nextIndices.size())) {
        std::cout << "That doesn't seem like a valid option. Conversation ends." << std::endl;
        return;
    }
    
    //Continue the conversation.
    runDialogue(currentNode->nextIndices[choice]);
}

//WandererNPC Implementation
WandererNPC::WandererNPC() : TalkingNPC("Wanderer", 6) {
    //Initialize the dialogue tree with 6 nodes.
    setNode(0, new DialogueNode(
        "Greetings, traveler. You seem a bit lost.",
        "0: Ask for directions\n1: Keep walking",
        {1, 2}
    ));
    //Node 1: Ask for directions
    setNode(1, new DialogueNode(
        "The nearby town lies to the east. It’s a long walk though.",
        "0: Thank you\n1: Inquire about dangers",
        {3, 4}
    ));
    
    //Node 2: Keep walking
    setNode(2, new DialogueNode(
        "Very well. Safe journeys.",
        "", {}
    ));
    
    //Node 3: Thank you
    setNode(3, new DialogueNode(
        "You're welcome. Watch out for wild beasts along the road.",
        "", {}
    ));
    
    //Node 4: Inquire about dangers
    setNode(4, new DialogueNode(
        "There are rumors of bandits lurking in the shadows.",
        "0: Express concern\n1: Shrug it off",
        {5, 5}
    ));
    
    //Node 5: Express concern
    setNode(5, new DialogueNode(
        "Stay vigilant. Farewell!",
        "", {}
    ));
}

//MerchantNPC Implementation
MerchantNPC::MerchantNPC() : TalkingNPC("Merchant", 6) {
    //Initialize the dialogue tree with 6 nodes.
    setNode(0, new DialogueNode(
        "Welcome to my shop! Looking for something unique?",
        "0: Ask about rare items\n1: Just browsing",
        {1, 2}
    ));

    //Node 1: Ask about rare items
    setNode(1, new DialogueNode(
        "I do have a selection of rare treasures. Interested?",
        "0: See them\n1: Maybe later",
        {3, 4}
    ));
    
    //Node 2: Just browsing
    setNode(2, new DialogueNode(
        "Take your time. Let me know if you need anything.",
        "", {}
    ));
    
    //Node 3: See them
    setNode(3, new DialogueNode(
        "Here's a rare amulet that some say brings luck.",
        "0: Buy the amulet\n1: Ask for details",
        {5, 5}
    ));
    
    //Node 4: Maybe later
    setNode(4, new DialogueNode(
        "Very well. I'm here if you change your mind.",
        "", {}
    ));
    
    //Node 5: Ask for details
    setNode(5, new DialogueNode(
        "This amulet is said to have healing properties.",
        "", {}
    ));
}