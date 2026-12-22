/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_troubleAdd[] __asm__("s_09426e44");
extern const char s_troubleError[] __asm__("s_09426e5c");
extern short blockedTroubleCount __asm__("d_09a32a92");
extern long blockedTroubles[20] __asm__("d_09c41c7c");

void scoutLog(const char *format, ...) __asm__("FUN_08e830f0");
void addBlockedTrouble(long trouble) __asm__("FUN_08239200");

void addBlockedTrouble(long trouble)
{
    scoutLog(s_troubleAdd, trouble);
    if (blockedTroubleCount < 20)
        blockedTroubles[blockedTroubleCount++] = trouble;
    else
        SCOUT_ERROR(s_troubleError, 49, 137);
}
