# This file is for writting down the algorithm, in order to help me understand it myself

At a consistent place before the start of the level if it does not exist already, put an item persistence trigger, set to the next free ID we will call "a"
    Use this to determine if checkpoints already exist, and what the value of "a" is
    x=-15?
    y=-2145
For each checkpoint, 
    create 2 new groups - for now we will call them "b" and "c"
    checkpoint object at location - nothing special about it - maybe touch triggered if not default
    pickup trigger set to item id "a", count 1, touch triggered at location, set to group "b"
    toggle trigger set to toggle "b", part of group "c", set to spawn triggered
    teleport trigger set to teleport to "b", spawn triggered, part of group "c"
    song trigger part of group "c", spawn triggered! TODO: Figure out
    instant count trigger, placed at start of level. Check if item ID "a" is equal to the current checkpoint count, and if so, target ID "c"
        Put in consistent location - maybe way to count number of checkpoints?
        x=15

        y=-2145