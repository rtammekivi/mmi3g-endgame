/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-cse-skip-blocks -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

enum {
    MODE_CALCULATED = 12
};

enum {
    SCOUT_FIRST = 13,
    SCOUT_SECOND = 14,
    SCOUT_THIRD = 15
};

extern const char s_watchFirst[] __asm__("s_0945e0a8");
extern const char s_fullRunning[] __asm__("s_0945e0b8");
extern const char s_watch[] __asm__("s_0945e0d4");
extern const char s_lookFailed[] __asm__("s_0945e0e4");
extern const char s_stillRunning[] __asm__("s_0945e10c");
extern const char s_calculated[] __asm__("s_0945e130");
extern const char s_dropped[] __asm__("s_0945e14c");
extern const char s_stopScout[] __asm__("s_0945e16c");
extern const char s_watchSecond[] __asm__("s_0945e188");

int isSecondWayUsed() __asm__("FUN_082a3894");
int isIdleJob() __asm__("FUN_082b6e48");
int fullScoutState() __asm__("FUN_0829d60c");
int isSameClass(int scout) __asm__("FUN_082a3a94");
void stopScout(int mode) __asm__("FUN_082a2c7c");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
int isScoutRunning() __asm__("FUN_082a3854");
int isScoutPending() __asm__("FUN_082a37d4");
int lookForScout(const char *caller) __asm__("FUN_082a3464");
int isScoutFinished() __asm__("FUN_082a2f18");
int activeScout() __asm__("FUN_082a1ea0");
int optimizerState() __asm__("FUN_0829d5f4");
void updateSolution() __asm__("FUN_0829dd64");

void updateSolution()
{
    if (!isSecondWayUsed())
        return;
    if ((!isIdleJob() || fullScoutState()) && !isSameClass(SCOUT_SECOND)) {
        stopScout(2);
        resetScout(s_watchFirst);
        rgTrace(&traceDebug, s_fullRunning);
        return;
    }
    int error;
    if ((isScoutRunning() || isScoutPending()) && (error = lookForScout(s_watch)) < 0 && error != -1) {
        rgTrace(&traceWarning, s_lookFailed);
        resetScout(s_lookFailed);
        return;
    }
    if (isScoutRunning())
        rgTrace(&traceDebug, s_stillRunning);
    if (isScoutFinished())
        rgTrace(&traceInfo, s_calculated);
    switch (activeScout()) {
    case SCOUT_FIRST:
    case SCOUT_SECOND:
    case SCOUT_THIRD:
        if (optimizerState() == MODE_CALCULATED) {
            rgTrace(&traceInfo, s_dropped, 2);
            if (isScoutRunning()) {
                rgTrace(&traceInfo, s_stopScout);
                stopScout(2);
            }
            resetScout(s_watchSecond);
        }
    }
}
