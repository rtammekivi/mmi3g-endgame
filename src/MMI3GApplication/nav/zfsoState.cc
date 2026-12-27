/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

class CRGRouteList;

extern int routeOptimizerState __asm__("d_09cb0564");
extern int positionMode __asm__("d_09cafd3c");
extern int tracedOptimizerState __asm__("d_09a32d8c");
extern int tracedPositionMode __asm__("d_09a32d90");
extern const char *const positionModeNames[] __asm__("d_0945fc20");
extern int navCdAvailable __asm__("d_09a32da0");
extern int navCdRejected __asm__("d_09cb86f4");
extern int routeValid __asm__("d_09cb86fc");
extern int phase __asm__("d_09a32e4c");
extern const char *const phaseNames[] __asm__("d_0946298c");

extern const char s_stateChange[] __asm__("s_0945e244");
extern const char s_noCause[] __asm__("s_0945e28c");
extern const char s_wayState[] __asm__("s_0945e290");
extern const char s_navCdEjected[] __asm__("s_0945e2f4");
extern const char s_navCdInserted[] __asm__("s_0945e310");
extern const char s_navCdInactive[] __asm__("s_0945e32c");
extern const char s_scoutCaller1[] __asm__("s_0945e3f0");
extern const char s_scoutCaller2[] __asm__("s_0945e40c");
extern const char s_scoutCaller3[] __asm__("s_0945e41c");
extern const char s_phase[] __asm__("s_09461e84");
extern const char s_noComment[] __asm__("s_09461e88");
extern const char s_phaseChange[] __asm__("s_09461e8c");
extern const char s_illegalPhase[] __asm__("s_09461e9c");

int traceDepth() __asm__("FUN_082acc14");
const char *stateName(int state) __asm__("FUN_0829ded0");
void setRouteReady(int ready) __asm__("FUN_082b0624");
CRGRouteList *routeList() __asm__("FUN_0829908c");
void setRouteListState(CRGRouteList *list, int state) __asm__("FUN_082973ec");
int readNavCdState() __asm__("FUN_082ad094");
int reloadRoute(CRGRouteList *list) __asm__("FUN_082976f8");
int restoreRoute(int loaded) __asm__("FUN_082b31bc");
int isScoutRunning() __asm__("FUN_082a2f58");
int lookForScout(const char *caller) __asm__("FUN_082a3464");
int isScoutBusy() __asm__("FUN_082a2f18");
int optimizerState() __asm__("FUN_0829d5f4");
int activeScout() __asm__("FUN_082a1ea0");

void traceOptimizerState() __asm__("FUN_0829df80");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
void checkNavCd() __asm__("FUN_0829e244");
void checkScout() __asm__("FUN_0829e4ac");
void setPhase(const char *caller, unsigned int newPhase, const char *comment) __asm__("FUN_082ada00");

void traceOptimizerState()
{
    if (traceDepth() > 0) {
        int mode = positionMode;
        unsigned int shown = mode;
        if (shown > 4)
            shown = 5;
        const int *current = &routeOptimizerState;
        int traced = tracedOptimizerState;
        int state = *current;
        if (traced != state || tracedPositionMode != mode)
            rgTrace(&traceInfo, s_stateChange, positionModeNames[tracedPositionMode], positionModeNames[shown],
                    stateName(traced), stateName(state));
        tracedOptimizerState = routeOptimizerState;
        tracedPositionMode = shown;
    }
}

void setOptimizerState(const char *cause, int state)
{
    if (state != routeOptimizerState)
        rgTrace(&traceInfo, s_wayState, cause ? cause : s_noCause, stateName(routeOptimizerState), stateName(state));
    routeOptimizerState = state;
    if (!state)
        setRouteReady(0);
    setRouteListState(routeList(), state);
}

void checkNavCd()
{
    int available = readNavCdState();
    if (available != navCdAvailable) {
        navCdAvailable = available;
        if (!available) {
            rgTrace(&traceInfo, s_navCdEjected);
        } else {
            rgTrace(&traceInfo, s_navCdInserted);
            if (!routeValid)
                restoreRoute(reloadRoute(routeList()));
        }
    }
    if (available && navCdRejected == 3) {
        rgTrace(&traceInfo, s_navCdInactive);
        navCdRejected = 0;
    }
}

void checkScout()
{
    if (isScoutRunning() > 0 && lookForScout(s_scoutCaller1) < 0 && !isScoutBusy() && !isScoutRunning())
        setOptimizerState(s_scoutCaller2, 0);
    if (optimizerState() == 1) {
        int scout = activeScout();
        if (scout == 23)
            return;
        if (scout == 24)
            setOptimizerState(s_scoutCaller3, 3);
    }
}

static inline int areValidPhases(unsigned int oldPhase, unsigned int newPhase)
{
    return oldPhase <= 6 && newPhase <= 6;
}

void setPhase(const char *caller, unsigned int newPhase, const char *comment)
{
    if (phase == (int)newPhase)
        return;
    if (traceDepth() > 0) {
        if (areValidPhases(phase, newPhase))
            rgTrace(&traceInfo, s_phaseChange, caller ? caller : s_phase, phaseNames[phase], phaseNames[newPhase],
                    comment ? comment : s_noComment);
        else
            rgTrace(&traceInfo, s_illegalPhase, phase, newPhase);
    }
    phase = newPhase;
}
