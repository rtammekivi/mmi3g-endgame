/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);

struct SGuidanceState {
    char m_0[24];
    int m_workState;
};

struct SBasketState {
    int m_requested;
    int m_4[2];
    int m_done;
};

struct SRouteState {
    char m_0[36];
    int m_phase;
};

struct SGuidanceData {
    int m_0;
    int m_4;
    int m_jamOffset;
    char m_12[20];
};

struct SMostSetup {
    int m_0;
    int m_distance;
    int m_8;
    int m_12;
    int m_ticks;
    int m_running;
};

class CRGRouteList;

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SBasketState basketState __asm__("d_09cb86b0");
extern SRouteState routeState __asm__("d_09cb85e8");
extern SMostSetup dynapsTimer __asm__("d_09cb7e34");
extern signed char dynapsLevel __asm__("d_09cb7e4e");
extern signed char previousDynapsLevel __asm__("d_09cb7e18");
extern int jamEndOffset __asm__("d_09cb7e50");
extern int currentElement __asm__("d_09cafe60");
extern int currentOffset __asm__("d_09cafe58");
extern int positionMode __asm__("d_09cafd3c");
extern int shortRun __asm__("d_09a32eb8");
extern signed char offroadAnnounced __asm__("d_09cb81c5");
extern signed char offroadPending __asm__("d_09cb88bc");
extern signed char mustBeQuiet __asm__("d_09cb88b1");

extern const char s_noCause[] __asm__("s_094631d4");
extern const char s_dynaps[] __asm__("s_094631d8");
extern const char s_setJamEnd[] __asm__("s_094632bc");
extern const char s_saveJamEndFailed[] __asm__("s_094632d8");
extern const char s_offroad[] __asm__("s_09463e68");
extern const char s_switchingTo[] __asm__("s_09463ed0");
extern const char s_leaving[] __asm__("s_09463ee0");
extern const char s_doIt[] __asm__("s_09463ee8");
extern const char s_requestFull[] __asm__("s_09464ca4");
extern const char s_waitStart[] __asm__("s_09465e44");
extern const char s_waitDone[] __asm__("s_09465e70");
extern const char s_waitNewDestination[] __asm__("s_09465e9c");
extern const char s_stopEntry[] __asm__("s_09466044");
extern const char s_stopStatus[] __asm__("s_09466064");
extern const char s_stopEnd[] __asm__("s_09466090");
extern const char s_shortRun[] __asm__("s_094660d4");
extern const char s_workState[] __asm__("s_09466170");
extern const char s_quietChange[] __asm__("s_0946618c");
extern const char s_quiet[] __asm__("s_094661a8");
extern const char s_notQuiet[] __asm__("s_094661c8");

int timeNow() __asm__("FUN_082ad058");
void waitTicks(int ticks) __asm__("FUN_082ad030");
int clockTicks() __asm__("FUN_08e882c4");
int accessGuidanceData(SGuidanceData *data, int part) __asm__("FUN_0829c170");
void applyDynaps(int level) __asm__("FUN_082b1dbc");
int sayOffroad() __asm__("FUN_082a6654");
int isDatabaseBusy() __asm__("FUN_082b6658");
void requestFullGuidance(int full) __asm__("FUN_082b661c");
int isDestinationBasketFilled() __asm__("FUN_082acd64");
int isSpeechBusy() __asm__("FUN_082a4e3c");
void flushSpeech() __asm__("FUN_082a7ad0");
void resetSpeech() __asm__("FUN_082a7b84");
void setGuidanceStatus(int status) __asm__("FUN_082a7aac");
void *workStateTable() __asm__("FUN_0829b4a0");
const char *workStateName(void *table, int state) __asm__("FUN_0829b67c");
int quietRequested() __asm__("FUN_082ace80");
void prepareShortRun() __asm__("FUN_082b8c68");
int updatePosition(int mode) __asm__("FUN_0829ce54");
int snapPosition() __asm__("FUN_0829cab4");
int movePosition(int mode, int force) __asm__("FUN_0829cba4");
void publishPosition() __asm__("FUN_082b063c");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int elementId(CRGRouteList *list, int index) __asm__("FUN_08298b58");

void startTimer(int distance) __asm__("FUN_082b1998");
void setDynaps(const char *cause, int level) __asm__("FUN_082b1e10");
void setJamEnd(int position, int offset) __asm__("FUN_082b216c");
int zfoffroad() __asm__("FUN_082b422c");
void switchMode(const char *cause, int on, signed char *mode, const char *name) __asm__("FUN_082b4364");
void requestAfterDatabase() __asm__("FUN_082b6c58");
void zf_wait_for_timeout_or_zielbasket(int timeout) __asm__("FUN_082b8ccc");
void zf_stop_wegen_amziel(int reached) __asm__("FUN_082b8fa0");
void runShort() __asm__("FUN_082b9288");
void setWorkState(int state) __asm__("FUN_082b93d4");
void updateQuiet() __asm__("FUN_082b94a8");

void startTimer(int distance)
{
    if (distance) {
        int now = timeNow();
        dynapsTimer.m_running = now;
        if (!now)
            dynapsTimer.m_running = 1;
    } else {
        dynapsTimer.m_running = distance;
    }
}

void setDynaps(const char *cause, int level)
{
    if (level != dynapsLevel) {
        if (!cause)
            cause = s_noCause;
        rgTrace(&traceInfo, s_dynaps, cause, dynapsLevel, level);
        previousDynapsLevel = dynapsLevel;
        dynapsLevel = level;
        applyDynaps(dynapsLevel);
    }
}

void setJamEnd(int position, int offset)
{
    SGuidanceData data;
    if (!offset) {
        jamEndOffset = offset;
    } else {
        position += offset;
        if (!position)
            position = 1;
        jamEndOffset = position;
    }
    rgTrace(&traceInfo, s_setJamEnd, jamEndOffset);
    memset(&data, 0, sizeof(data));
    data.m_jamOffset = jamEndOffset;
    if (accessGuidanceData(&data, 4))
        rgTrace(&traceError, s_saveJamEndFailed);
}

int zfoffroad()
{
    int said = 0;
    if (!offroadAnnounced) {
        said = sayOffroad();
        if (said)
            offroadAnnounced = 1;
        offroadPending = 0;
        rgTrace(&traceInfo, s_offroad, said);
    }
    return said;
}

void switchMode(const char *cause, int on, signed char *mode, const char *name)
{
    int isOn = on != 0;
    int wasOn = *mode != 0;
    if (isOn != wasOn) {
        rgTrace(&traceInfo, s_doIt, on ? s_switchingTo : s_leaving, name, cause);
        *mode = on;
    }
}

void requestAfterDatabase()
{
    if (basketState.m_requested && !basketState.m_done && currentElement > 64 && !routeState.m_phase && !isDatabaseBusy()) {
        rgTrace(&traceInfo, s_requestFull);
        requestFullGuidance(1);
        basketState.m_done = 1;
    }
}

void zf_wait_for_timeout_or_zielbasket(int timeout)
{
    rgTrace(&traceDebug, s_waitStart);
    int start = clockTicks();
    while (clockTicks() - start <= timeout) {
        if (isDestinationBasketFilled()) {
            rgTrace(&traceDebug, s_waitNewDestination);
            break;
        }
        waitTicks(5);
    }
    rgTrace(&traceDebug, s_waitDone);
}

void zf_stop_wegen_amziel(int reached)
{
    if (isSpeechBusy())
        flushSpeech();
    rgTrace(&traceState, s_stopEntry);
    resetSpeech();
    if (reached) {
        rgTrace(&traceDebug, s_stopStatus);
        setGuidanceStatus(3);
    }
    setJamEnd(0, 0);
    zf_wait_for_timeout_or_zielbasket(800);
    rgTrace(&traceState, s_stopEnd);
}

void runShort()
{
    shortRun = 1;
    prepareShortRun();
    updatePosition(0);
    if (positionMode == 3)
        snapPosition();
    else
        movePosition(0, 0);
    publishPosition();
    rgTrace(&traceInfo, s_shortRun, elementId(routeList(), currentElement), currentOffset);
}

void setWorkState(int state)
{
    int old = guidanceState.m_workState;
    if (old != state) {
        rgTrace(&traceInfo, s_workState, old, workStateName(workStateTable(), guidanceState.m_workState), state,
                workStateName(workStateTable(), state));
        guidanceState.m_workState = state;
    }
}

void updateQuiet()
{
    signed char quiet = quietRequested();
    if (mustBeQuiet != quiet) {
        rgTrace(&traceInfo, s_quietChange, mustBeQuiet, quiet);
        mustBeQuiet = quiet;
        if (quiet)
            rgTrace(&traceInfo, s_quiet);
        else
            rgTrace(&traceInfo, s_notQuiet);
    }
}
