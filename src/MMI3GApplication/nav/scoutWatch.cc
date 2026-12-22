/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern const char s_scoutSwitch[] __asm__("s_0945e2a8");
extern const char s_noCause[] __asm__("s_0945e28c");
extern const char s_notDone[] __asm__("s_0945e2c0");
extern const char s_switchCaller[] __asm__("s_0945e2d0");
extern const char s_noScout[] __asm__("s_0945e2e0");

int zfsc_scout_weg2used() __asm__("FUN_082a3894");
int activeScout() __asm__("FUN_082a1ea0");
int zfsc_scout_istmc(int scout) __asm__("FUN_082a2db4");
int now_sc1(const char *caller) __asm__("FUN_082a39e4");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");

void useFirstScout(const char *caller) __asm__("FUN_0829e170");

void useFirstScout(const char *caller)
{
    if (zfsc_scout_weg2used()) {
        if (zfsc_scout_istmc(activeScout())) {
            rgTrace(&traceInfo, s_scoutSwitch, caller, s_notDone);
            return;
        }
        rgTrace(&traceDebug, s_scoutSwitch, caller, s_noCause);
        switch (now_sc1(s_switchCaller)) {
        case 1:
        case 2:
            setOptimizerState(caller, 1);
            break;
        case 3:
            setOptimizerState(caller, 3);
            break;
        }
    } else {
        rgTrace(&traceWarning, s_scoutSwitch, caller, s_noScout);
    }
}
