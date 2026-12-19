#include "ClassicCheckpointsEditorUI.hpp"

bool ClassicCheckpointsEditorUI::init(LevelEditorLayer* editorLayer) {
    if (!EditorUI::init(editorLayer)) {
        return false;
    }
    m_fields->hasCheckpoint=alpha::level_storage::getSavedValue<bool>(this, "hasCheckpoint"_spr);
    
    return true;
}

/**
* Main mod logic - creates a checkpoint
*/
void ClassicCheckpointsEditorUI::createCheckpoint() {
    //CREATE A CHECKPOINT
    geode::log::debug("CHECKING VALUE: stored value={}",m_fields->hasCheckpoint);
    alpha::level_storage::setSavedValue(m_editorLayer, "hasCheckpoint"_spr, true);
    m_fields->hasCheckpoint=true;
}