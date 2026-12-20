# Classic Checkpoints
This mod adds a button to the Command Popup. This button creates a checkpoint at a given location, and sets up the necessary triggers to allow it to work, even in classic mode. 

To use it, place down any object, and click the "Create Checkpoint" button in the Editor Commands Popup. 

This is designed to make the setup shown in this video easier: https://www.youtube.com/watch?v=X1ptBTkdJI0. 

Note that this mod is not 100% accurate! Any triggers that are affected by the checkpoint will have to be manually set, and if you use rotate triggers, reverse triggers, or the song/edit song triggers, or if you set the song on an offset, the song trigger will be inaccurate. It also might be inaccurate if you use speed portals. To fix this, I would recommend using Editor Song Sync Helper (https://geode-sdk.org/mods/dominodev.editor-song-sync-helper). Playtest the level, and click/tap the button when you reach the checkpoint (feel free to use speedhack to make it more accurate). This will create two song triggers. The one that is set as "prep" has the needed information, so uncheck "prep", check "spawn triggered", and add it to the group with the toggle trigger and the teleport trigger. 