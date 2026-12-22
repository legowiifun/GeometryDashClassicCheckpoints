/**
 * Include the Geode headers.
 */
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/Enums.hpp>
 /**
  * Brings cocos2d and all Geode namespaces to the current scope.
  */
using namespace geode::prelude;

/**
* A test class for certain things - I am keeping this in case I find a solution to my problem
*/
//class $modify(LevelEditorLayer) {
    /*GameObject* createObject(int key, cocos2d::CCPoint position, bool noUndo) {
        GameObject* ret = LevelEditorLayer::createObject(key, position, noUndo);
        geode::log::debug("Creating object at position ({},{}). Object={}",position.x,position.y,ret);
        return ret;
    }*/
    /*std::string getSongIDs(bool& multipleSongs) {
        std::string ret = LevelEditorLayer::getSongIDs(multipleSongs);
        geode::log::debug("Getting song IDs: multipleSongs={},ret={}",multipleSongs,ret);
        return ret;
    }*/
    /*CCArray* objectsAtPosition(cocos2d::CCPoint position) {
        CCArray* ret = LevelEditorLayer::objectsAtPosition(position);
        geode::log::debug("Calling objectsAtPostion with position ({},{}). Returning {}",position.x,position.y,ret);
        return ret;
    }
};*/