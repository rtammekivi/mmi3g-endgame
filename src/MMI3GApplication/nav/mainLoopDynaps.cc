/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SGuidanceData {
    int m_trip;
    int m_phase;
    int m_jamCount;
    int m_level;
    int m_16[4];
};

extern signed char previousDynapsLevel __asm__("d_09cb7e18");
extern unsigned int dynapsAction __asm__("d_09cb7e14");
extern int currentDistance __asm__("d_09cafe54");

extern const char s_workChange[] __asm__("s_09463204");
extern const char s_nothing[] __asm__("s_09463210");
extern const char s_routeOff[] __asm__("s_09463224");
extern const char s_normal[] __asm__("s_0946323c");
extern const char s_routeExtra[] __asm__("s_09463244");
extern const char s_far[] __asm__("s_0946325c");
extern const char s_noScout[] __asm__("s_09463260");
extern const char s_dynRoute[] __asm__("s_09463270");
extern const char s_dyn[] __asm__("s_09463284");

int accessGuidanceData(SGuidanceData *data, int part) __asm__("FUN_0829c170");
void setDynaps(const char *cause, int level) __asm__("FUN_082b1e10");
int optimizerState() __asm__("FUN_0829d5f4");
int currentTimestamp() __asm__("FUN_082b18d8");
int isDatabaseBusy() __asm__("FUN_082b6658");
int isScoutIdle() __asm__("FUN_082a39c8");
unsigned int nextDynapsAction() __asm__("FUN_082b1a48");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
int requestScout(const char *caller, int scout) __asm__("FUN_082a2f98");
const char *scoutName(int scout) __asm__("FUN_082a2bb0");
void updateDynaps() __asm__("FUN_082b1f2c");

void updateDynaps()
{
    SGuidanceData data;
    if (!accessGuidanceData(&data, 0))
        setDynaps(s_workChange, (signed char)data.m_level);
    if (optimizerState() > 10 || optimizerState() == 7) {
        if ((currentTimestamp() || previousDynapsLevel) && !isDatabaseBusy() && isScoutIdle()) {
            dynapsAction = nextDynapsAction();
            switch (dynapsAction) {
            case 0:
                rgTrace(&traceDebug, s_nothing);
                break;
            case 1:
                setOptimizerState(s_routeOff, 0);
                setDynaps(s_normal, 0);
                break;
            case 2:
            case 3:
            case 4:
                if (currentDistance > 5000) {
                    requestScout(s_routeExtra, 10);
                    setDynaps(s_far, 2);
                } else {
                    rgTrace(&traceDebug, s_noScout, scoutName(10), currentDistance);
                }
                break;
            case 5:
                requestScout(s_dynRoute, 16);
                setDynaps(s_dyn, 2);
                break;
            }
        }
    }
}
