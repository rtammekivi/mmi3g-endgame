/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
extern short firstLimit __asm__("d_09a32acc");
extern short secondLimit __asm__("d_09a32ace");
extern int currentFirstLimit __asm__("d_09c43f70");
extern int currentSecondLimit __asm__("d_09c43f6c");
extern int currentCost __asm__("d_09c43f78");
extern int currentTime __asm__("d_09c43f74");
extern int nodeCosts[] __asm__("d_09c45344");
extern int nodeTimes[] __asm__("d_09c4532c");
extern short *nodeStates __asm__("d_09c452ec");
extern short currentLevel __asm__("d_09c43e5e");
extern short isReverseSearch __asm__("d_09c43e5c");
extern short previousState __asm__("d_09c43e66");
extern short currentState __asm__("d_09c43e64");
extern short nextState __asm__("d_09c43e62");
extern short needsState __asm__("d_09c43e60");
extern const short initialState __asm__("d_094275c8");

void updateNodeState() __asm__("FUN_0823daa4");

void updateNodeState()
{
    currentFirstLimit = firstLimit;
    currentSecondLimit = secondLimit;
    currentCost = nodeCosts[currentLevel];
    currentTime = nodeTimes[currentLevel];
    if (!isReverseSearch)
        previousState = nodeStates[currentLevel];
    else
        previousState = nodeStates[currentLevel + 1];
    if (!currentLevel && !isReverseSearch)
        currentState = initialState;
    else
        currentState = nodeStates[currentLevel];
    nextState = nodeStates[currentLevel + 1];
    if (needsState) {
        if (!currentState)
            currentState = 1;
        if (!previousState)
            previousState = 1;
        if (!nextState)
            nextState = 1;
    }
}
