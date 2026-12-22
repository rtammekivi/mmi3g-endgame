/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SPositionQuality {
    int m_0[6];
    unsigned int m_twid;
};

struct STargetVectors {
    int m_0[4];
    int m_count;
    int m_20;
    const unsigned int *m_twids;
};

extern unsigned int touchPoint __asm__("d_09a32e78");
extern short vehicleHeading __asm__("d_09caff0e");
extern SPositionQuality positionQuality __asm__("d_09cafec8");
extern STargetVectors targetVectors __asm__("d_09cb88c0");
extern int savedPhase __asm__("d_09cb81d0");
extern int offroadStart __asm__("d_09cb81d8");
extern char isOffroadSpeechOff __asm__("d_09cb81c5");

extern const char s_isTarget[] __asm__("s_09463f10");
extern const char s_best[] __asm__("s_09463f3c");
extern const char s_switchBack[] __asm__("s_09463f64");
extern const char s_soOk[] __asm__("s_09463f84");

unsigned int findTouchPoint(void *position, short heading, unsigned int previous) __asm__("FUN_082b3f74");
void set_new_zf_phase(int phase) __asm__("FUN_0829c21c");
void restartDatabase() __asm__("FUN_082b6c28");
void setOffroadState(const char *cause, int state) __asm__("FUN_082b43e0");
void setOffroadSymbol(const char *cause, int state) __asm__("FUN_082b43c0");
void resetAnnouncements(int kind, int second, int third, int fourth) __asm__("FUN_082a8330");
int chooseTouchPoint(void *position, int *twid, char *direction) __asm__("FUN_082b4400");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int chooseTouchPoint(void *position, int *twid, char *direction)
{
    unsigned int previous = touchPoint;
    touchPoint = findTouchPoint(position, vehicleHeading, previous);
    if (!touchPoint) {
        touchPoint = positionQuality.m_twid;
        if (!touchPoint && targetVectors.m_count > 0) {
            touchPoint = *targetVectors.m_twids;
            if (touchPoint != previous)
                rgTrace(&traceDebug, s_isTarget);
        }
    }
    if (touchPoint != previous) {
        rgTrace(&traceDebug, s_best, previous, touchPoint);
        if (areBoth(savedPhase != 0, savedPhase != 3)) {
            if (previous == *targetVectors.m_twids) {
                rgTrace(&traceInfo, s_switchBack);
                set_new_zf_phase(savedPhase);
                savedPhase = 0;
                offroadStart = 0;
                isOffroadSpeechOff = 0;
                restartDatabase();
                setOffroadState(s_soOk, 0);
                setOffroadSymbol(s_soOk, 0);
                resetAnnouncements(2, 0, 0, 1);
            }
        }
    }
    if (touchPoint) {
        *twid = touchPoint & 0xffff7ffe;
        *direction = touchPoint & 1;
        return 0;
    }
    *twid = 0;
    *direction = 0;
    return -1;
}
