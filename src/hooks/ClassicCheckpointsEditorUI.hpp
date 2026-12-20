/**
 * Include the Geode headers.
 */
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/Enums.hpp>

 /**
  * Brings cocos2d and all Geode namespaces to the current scope.
  */
using namespace geode::prelude;

class $modify(ClassicCheckpointsEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer);
    //create needed objects
    void createCheckpointObj(CCPoint p);
    void createItemPersistenceTrigger(CCPoint p, int ID);
    void createInstantCountTrigger(CCPoint p, int itemID, int targetID, int targetCount);
    void createToggleTrigger(CCPoint p, int groupID, int groupToAddTo);
    void createTeleportTrigger(CCPoint p, int targetID, int groupToAddTo);
    void createSongTrigger(CCPoint p, int groupToAddTo);
    void createPickupTrigger(CCPoint p, int groupToAddTo, int itemID, int amountToAdd);

    /**
    * Main mod logic - creates a checkpoint
    */
    void createCheckpoint();
};