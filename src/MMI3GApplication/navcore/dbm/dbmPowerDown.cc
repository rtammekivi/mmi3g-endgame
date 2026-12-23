/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmTrace.h"

enum { POWER_DOWN = 4, WAIT_TIME = 100, USER_DATABASE = 1, NAME_SIZE = 40 };

struct SScoutPath;

extern SScoutPath s_scoutPath __asm__("d_09d292f0");
extern const char s_scoutEnabled[] __asm__("s_0989a198");
extern const char s_scoutName[] __asm__("s_0989a1d4");
extern const char s_requested[] __asm__("s_0989a308");

int isPowerRequested(int flags) __asm__("FUN_08ec5610");
void updateCrcs() __asm__("FUN_08ec0a40");
void acknowledgePower(unsigned users) __asm__("FUN_08ec969c");
int waitTime(int time) __asm__("FUN_08e880d8");
void initPath(SScoutPath *path, int fe) __asm__("FUN_08ea987c");
void extendPath(SScoutPath *path, int fe, int mode) __asm__("FUN_08ec9302");
void describePath(SScoutPath *path, char *text, int size, const char *name) __asm__("FUN_08ea997c");
int scoutStart() __asm__("FUN_08eac4b4");
int scoutEnd() __asm__("FUN_08eac484");
int loadScout(SScoutPath *path, int start, int end) __asm__("FUN_08ec4e0c");
int waitWhilePowerDown(const char *reason) __asm__("FUN_08ec563c");
void startVirtualScout(int fe) __asm__("FUN_08ec533c");

int waitWhilePowerDown(const char *reason)
{
    int isRequested = 0;
    while (isPowerRequested(POWER_DOWN)) {
        dbmTrace(&traceDbm, s_requested, reason);
        isRequested = 1;
        updateCrcs();
        acknowledgePower(USER_DATABASE);
        waitTime(WAIT_TIME);
    }
    return isRequested;
}

void startVirtualScout(int fe)
{
    char text[NAME_SIZE];
    dbmTrace(&traceDbm, s_scoutEnabled);
    initPath(&s_scoutPath, fe);
    extendPath(&s_scoutPath, fe, 1);
    describePath(&s_scoutPath, text, sizeof text, s_scoutName);
    int start = scoutStart();
    loadScout(&s_scoutPath, start, scoutEnd());
}
