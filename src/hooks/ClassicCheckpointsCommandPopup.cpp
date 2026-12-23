#include "ClassicCheckpointsCommandPopup.hpp"

//Get the last button - copied from BetterSpawnLoop
cocos2d::CCNode* ClassicCheckpointsCommandPopup::getLastButton() {
    CCNode* I1=getChildByIDRecursive("content-layer");
    if (I1==nullptr) {
        return nullptr;
    }
    CCNode* I2=I1->getChildByIndex(0);
    if (I2==nullptr) {
        return nullptr;
    }
    return I2->getChildByIndex(-1);
}

void ClassicCheckpointsCommandPopup::onBuildWindowContent() {
    EditorCommandsPopup::onBuildWindowContent();
    if ((Mod::get()->getSettingValue<bool>("enable"))) {
        m_fields->creatingMyButton=true;
        addCommandButton("Create Checkpoint",EditorCommand::CreateLoop);
        m_fields->creatingMyButton=false;
    }
    layoutCommandButtons();
}

void ClassicCheckpointsCommandPopup::addCommandButton(const char *p0, EditorCommand p1) {
    EditorCommandsPopup::addCommandButton(p0, p1);
    if (!m_fields->creatingMyButton) {
        return;
    }
    CCNode* btn=getLastButton();
    if (btn==nullptr) {
        return;
    }
    //get p0, if it is the new button then set the node ID
    std::string name=std::string(p0);
    if (name=="Create Checkpoint") {
        btn->setID("create-checkpoint"_spr);
    }
}

void ClassicCheckpointsCommandPopup::onCommand(cocos2d::CCObject *sender) {
    CCNode* node=(CCNode*)sender;
    if (node!=nullptr) {
        if (node->getID()=="create-checkpoint"_spr) {
            //if it is the correct button, create the checkpoint
            ClassicCheckpointsEditorUI* UI = (ClassicCheckpointsEditorUI*)m_editorUI;
            UI->createCheckpoint();
            return;
        }
    }
    EditorCommandsPopup::onCommand(sender);
}