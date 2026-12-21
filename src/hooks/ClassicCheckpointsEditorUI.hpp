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
    //create needed objects
    /**
    * Create a checkpoint object - object ID 2063
    * Also set it to touch triggered
    * @param p the location of the checkpoint
    */
    void createCheckpointObj(CCPoint p);
    /**
    * Create an Item Persistence Trigger - object ID 3641
    * Also set it to persistent
    * @param p the location of the trigger
    * @param ID the item ID to put in the Item Persistence trigger
    */
    void createItemPersistenceTrigger(CCPoint p, int ID);
    /**
    * Create an Instant Count Trigger - object ID 1811
    * Also set it to activate the group
    * @param p the location of the trigger
    * @param itemID the item ID to put in the item ID input
    * @param targetID the group ID to put in the Target Group ID input
    * @param targetCount the number to put in the Count input
    */
    void createInstantCountTrigger(CCPoint p, int itemID, int targetID, int targetCount);
    /**
    * Create a Toggle Trigger - object ID 1049
    * Also set it to spawn triggered
    * @param p the location of the trigger
    * @param groupID the group ID to put in it
    * @param groupToAddTo the group to add the trigger to
    */
    void createToggleTrigger(CCPoint p, int groupID, int groupToAddTo);
    /**
    * Create a Teleport Trigger - object ID 3022
    * Also set it to spawn triggered
    * @param p the location of the trigger
    * @param targetID the group ID to teleport to
    * @param groupToAddTo the group to add the trigger to
    */
    void createTeleportTrigger(CCPoint p, int targetID, int groupToAddTo);
    /**
    * Create a Song Trigger - object ID 1934
    * Also set it to spawn triggered, and sets the Song ID and the Start Time
    * @param p the location of the trigger
    * @param groupToAddTo the group to add the trigger to
    */
    void createSongTrigger(CCPoint p, int groupToAddTo);
    /**
    * Create a Pickup Trigger - object ID 1817
    * Also set it to touch triggered, with the override checkbox enabled
    * @param p the location of the trigger
    * @param groupToAddTo the group to add the trigger to
    * @param itemID the item ID to put in the trigger
    * @param amountToAdd 
    */
    void createPickupTrigger(CCPoint p, int groupToAddTo, int itemID, int amountToAdd);

    /**
    * Main mod logic - creates a checkpoint
    */
    void createCheckpoint();
};