/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
enum { DebugClasses = 26, MaxOffset = 3, MaxThreshold = 3 };

extern signed char g_thresholdOffsets[] __asm__("d_09d1314c");

short isMessagePoolUsed() __asm__("FUN_08e8a068");
int getMessagePoolState(unsigned pool) __asm__("FUN_08e8a0a8");

short getDebprotThreshold(int debugClass) __asm__("FUN_08e854cc");
int setThresholdOffset(unsigned debugClass, int offset) __asm__("FUN_08e85570");

static inline int getDefaultThreshold()
{
    if (!isMessagePoolUsed())
        return 0;
    if (getMessagePoolState(0))
        return 1;
    return getMessagePoolState(1) ? 2 : 3;
}

short getDebprotThreshold(int debugClass)
{
    int threshold = getDefaultThreshold();
    if (threshold > 2)
        threshold = 2;
    if (threshold > 0 && debugClass >= 0 && debugClass < DebugClasses) {
        threshold += g_thresholdOffsets[debugClass];
        if (threshold < 0)
            threshold = 0;
        else if (threshold > MaxThreshold)
            threshold = MaxThreshold;
    }
    return threshold;
}

int setThresholdOffset(unsigned debugClass, int offset)
{
    int result = 0;
    if (offset < -MaxOffset)
        offset = -MaxOffset;
    if (offset > MaxOffset)
        offset = MaxOffset;
    if (debugClass < DebugClasses) {
        if (debugClass == 0) {
            result = g_thresholdOffsets[0];
        } else {
            g_thresholdOffsets[debugClass] = offset;
            result = offset;
        }
    }
    return result;
}
