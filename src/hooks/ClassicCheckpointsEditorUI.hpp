/**
 * Include the Geode headers.
 */
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/Enums.hpp>
#include <alphalaneous.level-storage-api/LevelStorageAPI.hpp>

 /**
  * Brings cocos2d and all Geode namespaces to the current scope.
  */
using namespace geode::prelude;

class $modify(ClassicCheckpointsEditorUI, EditorUI) {
    struct Fields {
        bool hasCheckpoint=false;
    };
    bool init(LevelEditorLayer* editorLayer);

    /**
    * Main mod logic - creates a checkpoint
    */
    void createCheckpoint();
};