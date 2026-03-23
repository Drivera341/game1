#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <iostream>
#include <vector>
#include <string>

//Represents one node in an NPC dialogue tree.
class DialogueNode {
public:
    std::string npcLine;
    std::string playerOptions; //A multi-line string showing available responses.
    std::vector<int> nextIndices; //For each player option, the index of the next dialogue node.
  
    //Constructor for DialogueNode.
    DialogueNode(const std::string& npcText, const std::string& options, const std::vector<int>& next)
        : npcLine(npcText), playerOptions(options), nextIndices(next)
    {}
};

//Base class for any NPC who can converse.
class TalkingNPC {

    protected:
        std::string npcName;
        std::vector<DialogueNode*> dialogueTree;

    public:
        //Constructor: initializes the NPC with a name and a dialogue tree size.
        TalkingNPC(const std::string& name, int treeSize);
        virtual ~TalkingNPC();
    
        //Runs the dialogue recursively from the given starting node.
        void runDialogue(int nodeIndex);
        
        //Assigns a dialogue node into the tree.
        void setNode(int index, DialogueNode* node);
        
        //Returns the NPC's name.
        std::string getName() const;
};

//Wanderer NPC
class WandererNPC : public TalkingNPC {
public:
    WandererNPC();
};

//merchant NPC
class MerchantNPC : public TalkingNPC {
public:
    MerchantNPC();
};

#endif //DIALOGUE_H
