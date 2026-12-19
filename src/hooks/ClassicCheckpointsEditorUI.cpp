#include "ClassicCheckpointsEditorUI.hpp"

bool ClassicCheckpointsEditorUI::init(LevelEditorLayer* editorLayer) {
    if (!EditorUI::init(editorLayer)) {
        return false;
    }
    
    return true;
}

/**
* Main mod logic - creates a checkpoint
*/
void ClassicCheckpointsEditorUI::createCheckpoint() {
    //if have more than one object selected, return
    if (getSelectedObjects()->count()!=1) {
        TextAlertPopup::create("Please try again only selecting one object",0.5,0.5,60,"bigFont.fnt");
    }
    CCPoint persistencePos;
    persistencePos.setPoint(-15, -2145);
    CCPoint comparePos;
    comparePos.setPoint(15, -2145);
    //get the object at the position
    GameObject* pos = static_cast<GameObject*>(getSelectedObjects()->objectAtIndex(0));
    //useful for getting IDs
    const std::unordered_set<int> set;
    //CREATE A CHECKPOINT
    //Determine if need to create item persistence trigger
    
    
    int pickupGroup;
    int itemID=m_editorLayer->getNextFreeItemID(set);
    int spawnGroup;
    //if you do, place it at x=-15, y=-2145, set item ID
    //if you don't, get the item persistence trigger and the item ID
    
    //Afterwards
    //get pickup group and spawn groups
    //get location of selected object
    //create checkpoint object at location
    //create pickup trigger at location - item ID=itemID, count=1, set to touch triggered, addToGroup pickupGroup
    //create toggle trigger above location - Group=pickupGroup, spawn triggered, addToGroup spawnGroup
    //create teleport trigger one step above toggle trigger - group ID=pickupGroup, spawn triggered, addToGroup spawnGroup
    //create song trigger one step above teleport trigger - spawn triggered, addToGroup spawnGroup, other settings are TODO
    //get all objects at x=15, y=-2145
    //create instant count trigger at x=15, y=-2145 - item ID=itemID, target ID=spawnGroup, equals, set to # of objects retrieved in previous step
}