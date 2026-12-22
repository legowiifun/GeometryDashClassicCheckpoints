#include "ClassicCheckpointsEditorUI.hpp"

void ClassicCheckpointsEditorUI::createCheckpointObj(CCPoint p) {
    GameObject* obj = m_editorLayer->createObject(2063, p, false);
    if (obj->m_objectID == 2063) {
        CheckpointGameObject* checkpoint = static_cast<CheckpointGameObject*>(obj);
        checkpoint->m_isTouchTriggered=true;
        m_editorLayer->refreshSpecial(checkpoint);
    }
}
void ClassicCheckpointsEditorUI::createItemPersistenceTrigger(CCPoint p, int ID) {
    //geode::log::debug("Creating trigger at {}",p.y);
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
        toggle->m_isSpawnTriggered=true;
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
        //Get the primary song for the level - this mod does not support automatically setting up song triggers for levels with multiple songs
        bool F=false;
        std::string songIDs=m_editorLayer->getSongIDs(F);
        //geode::log::debug("Song IDs={}",songIDs);
        Result<int,NumParseError> ID=numFromString<int>(songIDs);
        if (ID.isOk()) {
            song->m_soundID=ID.unwrap();
        }
        //Get the time for the position in the level
        float time=m_editorLayer->timeForPos(p, 0, 0, true, groupToAddTo);
        //geode::log::debug("Time for position = {}",time);
        song->m_start=(int)(time*1000);
        m_editorLayer->refreshSpecial(song);
    }
}
void ClassicCheckpointsEditorUI::createPickupTrigger(CCPoint p, int groupToAddTo, int itemID, int amountToAdd) {
    GameObject* obj = m_editorLayer->createObject(1817, p, false);
    if (obj->m_objectID == 1817) {
        CountTriggerGameObject* pickup = static_cast<CountTriggerGameObject*>(obj);
        pickup->m_itemID=itemID;
        pickup->addToGroup(groupToAddTo);
        pickup->m_isTouchTriggered=true;
        pickup->m_pickupCount=amountToAdd;
        pickup->m_isOverride=true;
        m_editorLayer->refreshSpecial(pickup);
    }
}
/**
* Main mod logic - creates a checkpoint
*/
void ClassicCheckpointsEditorUI::createCheckpoint() {
    //if have more than one object selected, return
    if (getSelectedObjects()->count()!=1) {
        if (getSelectedObjects()->count()==0) {
            Notification* notif = geode::Notification::create("Select an object where your checkpoint will be placed", CCSprite::create(),0.5f);
            notif->show();
        } else {
            Notification* notif = geode::Notification::create("You currently have too many objects selected.", CCSprite::create(),0.5f);
            notif->show();
        }
        return;
    }

    //create position objects for important locations
    CCPoint persistencePos;
    persistencePos.setPoint(-15, -2145);
    CCPoint comparePos;
    comparePos.setPoint(15, -2145);
    //get the object at the position
    GameObject* objAtPos = static_cast<GameObject*>(getSelectedObjects()->objectAtIndex(0));
    //useful for getting IDs
    const std::unordered_set<int> set;
    int itemID;

    //Determine if need to create item persistence trigger - UH OH! Does not always work!
    /*CCArray* persistencePosArr=m_editorLayer->objectsAtPosition(persistencePos);
    bool flag=false;
    
    geode::log::debug("Going through array with size {}",persistencePosArr->count());
    for (int i=0;i<persistencePosArr->count()&&!flag;i++) {
        GameObject* obj = (GameObject*) persistencePosArr->objectAtIndex(i);
        if (obj!=nullptr) {
            geode::log::debug("Found item with item ID {}",obj->m_objectID);
            if (obj->m_objectID==3641) {
                ItemTriggerGameObject* item = static_cast<ItemTriggerGameObject*>(obj);
                itemID=item->m_itemID;
                flag=true;
            }
        }
    }
    //if there is not an item persistence trigger - create one
    if (!flag) {
        itemID=m_editorLayer->getNextFreeItemID(set);
        createItemPersistenceTrigger(persistencePos, itemID);
    }*/
    

    //A hacky solution to my problem - probably WAY less efficient
    //best to do both runs through at once - for better performance
    bool flag=false;
    int compareCount=1;
    for (int i=0;i<m_editorLayer->getAllObjects()->count();i++) {
        GameObject* obj = (GameObject*) m_editorLayer->getAllObjects()->objectAtIndex(i);
        if (obj!=nullptr) {
            if (obj->m_positionX==persistencePos.x&&obj->m_positionY==persistencePos.y&&obj->m_objectID==3641) {
                ItemTriggerGameObject* item = static_cast<ItemTriggerGameObject*>(obj);
                itemID=item->m_itemID;
                flag=true;
            } else if (obj->m_positionX==comparePos.x&&obj->m_positionY==comparePos.y&&obj->m_objectID==1811) {
                compareCount++;
            }
        }
    }
    //if there is not an item persistence trigger - create one
    if (!flag) {
        itemID=m_editorLayer->getNextFreeItemID(set);
        createItemPersistenceTrigger(persistencePos, itemID);
    }

    //ITEM ID IS SET
    
    //get pickup group and spawn groups
    int pickupGroup=m_editorLayer->getNextFreeGroupID(set);
    //get location of selected object
    CCPoint checkpointPos=objAtPos->getPosition();
    //create checkpoint object at location
    createCheckpointObj(checkpointPos);

    //get all objects at x=15, y=-2145 - sometimes it does not work? Likely the same reason that the persistence trigger does not always work
    /*CCArray* instantCountPosArr=m_editorLayer->objectsAtPosition(comparePos);
    int compareCount=1;
    for (int i=0;i<instantCountPosArr->count();i++) {
        GameObject* obj = (GameObject*) instantCountPosArr->objectAtIndex(i);
        if (obj!=nullptr) {
            if (obj->m_objectID==1811) {
                compareCount++;
            }
        }
    }*/

    //create pickup trigger at location - item ID=itemID, count=1, set to touch triggered, addToGroup pickupGroup
    createPickupTrigger(checkpointPos, pickupGroup, itemID,compareCount);
    //create toggle trigger above location - Group=pickupGroup, spawn triggered, addToGroup spawnGroup
    int spawnGroup=m_editorLayer->getNextFreeGroupID(set);
    CCPoint p;
    p.setPoint(checkpointPos.x,checkpointPos.y+180);
    createToggleTrigger(p,pickupGroup,spawnGroup);
    //create teleport trigger one step above toggle trigger - group ID=pickupGroup, spawn triggered, addToGroup spawnGroup
    p.setPoint(checkpointPos.x,checkpointPos.y+210);
    createTeleportTrigger(p, pickupGroup, spawnGroup);
    //create song trigger one step above teleport trigger - spawn triggered, addToGroup spawnGroup, other settings are TODO
    p.setPoint(checkpointPos.x,checkpointPos.y+240);
    createSongTrigger(p, spawnGroup);
    //create instant count trigger at x=15, y=-2145 - item ID=itemID, target ID=spawnGroup, equals, set to compareCount
    createInstantCountTrigger(comparePos, itemID, spawnGroup, compareCount);
    //object IDs and groups
        //item persist - 3641, ItemTriggerGameObject
        //Pickup - 1817, CountTriggerGameObject
        //Instant Count - 1811, CountTriggerGameObject
        //Song - 1934, songTriggerGameObject
        //Toggle - 1049, EffectGameObject
        //Checkpoint - 2063, CheckpointGameObject
        //Teleport - 3022, TeleportPortalObject
}