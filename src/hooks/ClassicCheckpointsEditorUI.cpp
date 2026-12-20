#include "ClassicCheckpointsEditorUI.hpp"

bool ClassicCheckpointsEditorUI::init(LevelEditorLayer* editorLayer) {
    if (!EditorUI::init(editorLayer)) {
        return false;
    }
    
    return true;
}

void ClassicCheckpointsEditorUI::createCheckpointObj(CCPoint p) {
    GameObject* obj = m_editorLayer->createObject(2063, p, false);
    if (obj->m_objectID == 2063) {
        CheckpointGameObject* checkpoint = static_cast<CheckpointGameObject*>(obj);
        checkpoint->m_isTouchTriggered=true;
        m_editorLayer->refreshSpecial(checkpoint);
    }
}
void ClassicCheckpointsEditorUI::createItemPersistenceTrigger(CCPoint p, int ID) {
    GameObject* obj = m_editorLayer->createObject(3641, p, false);
    if (obj->m_objectID == 3641) {
        ItemTriggerGameObject* item = static_cast<ItemTriggerGameObject*>(obj);
        item->m_itemID=ID;
        item->m_persistent=true;
        m_editorLayer->refreshSpecial(item);
    }
}
void ClassicCheckpointsEditorUI::createInstantCountTrigger(CCPoint p, int itemID, int targetID, int targetCount) {
    GameObject* obj = m_editorLayer->createObject(1811, p, false);
    if (obj->m_objectID == 1811) {
        CountTriggerGameObject* count = static_cast<CountTriggerGameObject*>(obj);
        count->m_itemID=itemID;
        count->m_targetGroupID=targetID;
        count->m_pickupCount=targetCount;
        count->m_activateGroup=true;
        m_editorLayer->refreshSpecial(count);
    }
}
void ClassicCheckpointsEditorUI::createToggleTrigger(CCPoint p, int groupID, int groupToAddTo) {
    GameObject* obj = m_editorLayer->createObject(1049, p, false);
    if (obj->m_objectID == 1049) {
        EffectGameObject* toggle = static_cast<EffectGameObject*>(obj);
        toggle->m_targetGroupID=groupID;
        toggle->addToGroup(groupToAddTo);
        m_editorLayer->refreshSpecial(toggle);
    }
}
void ClassicCheckpointsEditorUI::createTeleportTrigger(CCPoint p, int targetID, int groupToAddTo) {
    GameObject* obj = m_editorLayer->createObject(3022, p, false);
    if (obj->m_objectID == 3022) {
        TeleportPortalObject* teleport = static_cast<TeleportPortalObject*>(obj);
        teleport->m_isSpawnTriggered=true;
        teleport->m_targetGroupID=targetID;
        teleport->addToGroup(groupToAddTo);
        m_editorLayer->refreshSpecial(teleport);
    }
}
void ClassicCheckpointsEditorUI::createSongTrigger(CCPoint p, int groupToAddTo) {
    GameObject* obj = m_editorLayer->createObject(1934, p, false);
    if (obj->m_objectID == 1934) {
        SongTriggerGameObject* song = static_cast<SongTriggerGameObject*>(obj);
        song->addToGroup(groupToAddTo);
        song->m_isSpawnTriggered=true;
        song->updateStartPos();
        m_editorLayer->refreshSpecial(song);
    }
}
void ClassicCheckpointsEditorUI::createPickupTrigger(CCPoint p, int groupToAddTo, int itemID) {
    GameObject* obj = m_editorLayer->createObject(1817, p, false);
    if (obj->m_objectID == 1817) {
        CountTriggerGameObject* pickup = static_cast<CountTriggerGameObject*>(obj);
        pickup->m_itemID=itemID;
        pickup->addToGroup(groupToAddTo);
        pickup->m_isTouchTriggered=true;
        pickup->m_pickupCount=1;
        m_editorLayer->refreshSpecial(pickup);
    }
}
/**
* Main mod logic - creates a checkpoint
*/
void ClassicCheckpointsEditorUI::createCheckpoint() {
    //if have more than one object selected, return
    if (getSelectedObjects()->count()!=1) {
        //FIND A WAY TO NOTIFY THE PLAYER
        return;
    }

    CCPoint persistencePos;
    persistencePos.setPoint(-15, -2145);
    CCPoint comparePos;
    comparePos.setPoint(15, -2145);
    //get the object at the position
    GameObject* objAtPos = static_cast<GameObject*>(getSelectedObjects()->objectAtIndex(0));
    //useful for getting IDs
    const std::unordered_set<int> set;
    //CREATE A CHECKPOINT
    //Determine if need to create item persistence trigger
    CCArray* persistencePosArr=m_editorLayer->objectsAtPosition(persistencePos);
    bool flag=false;
    int itemID;
    for (int i=0;i<persistencePosArr->count()&&!flag;i++) {
        GameObject* obj = (GameObject*) persistencePosArr->objectAtIndex(i);
        if (obj!=nullptr) {
            if (obj->m_objectID==3641) {
                ItemTriggerGameObject* item = static_cast<ItemTriggerGameObject*>(obj);
                itemID=item->m_itemID;
                flag=true;
            }
        }
    }
    //check the flag
    if (!flag) {
        //There is not an item persistence trigger - create one
        itemID=m_editorLayer->getNextFreeItemID(set);
        createItemPersistenceTrigger(persistencePos, itemID);
    }

    //ITEM ID IS SET
    
    int spawnGroup;
    //if you do, place it at x=-15, y=-2145, set item ID
    //if you don't, get the item persistence trigger and the item ID
    
    //Afterwards
    //get pickup group and spawn groups
    int pickupGroup=m_editorLayer->getNextFreeGroupID(set);
    //get location of selected object
    CCPoint checkpointPos=objAtPos->getPosition();
    //create checkpoint object at location
    createCheckpointObj(checkpointPos);

    //create pickup trigger at location - item ID=itemID, count=1, set to touch triggered, addToGroup pickupGroup
    createPickupTrigger(checkpointPos, pickupGroup, itemID);
    //create toggle trigger above location - Group=pickupGroup, spawn triggered, addToGroup spawnGroup
    //create teleport trigger one step above toggle trigger - group ID=pickupGroup, spawn triggered, addToGroup spawnGroup
    //create song trigger one step above teleport trigger - spawn triggered, addToGroup spawnGroup, other settings are TODO
    //get all objects at x=15, y=-2145
    //create instant count trigger at x=15, y=-2145 - item ID=itemID, target ID=spawnGroup, equals, set to # of objects retrieved in previous step

    //IDs
        //item persist - 3641, ItemTriggerGameObject
        //Pickup - 1817, CountTriggerGameObject
        //Instant Count - 1811, CountTriggerGameObject
        //Song - 1934, songTriggerGameObject
        //Toggle - 1049, EffectGameObject
        //Checkpoint - 2063, CheckpointGameObject
        //Teleport - 3022, TeleportPortalObject
}