/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CWorkBasketC1Ev=0x082cc1a4 _ZN11CWorkBasketC1Ei=0x082cc280 */
#include "rgTrace.h"

struct SEventLog;
struct SRouteWay;

class CWorkBasket {
public:
    CWorkBasket();
    CWorkBasket(int kind);

    int isPending() __asm__("FUN_082a17f8");
    int hasDynaps() __asm__("FUN_0829d4fc");
    void restart(int mode) __asm__("FUN_082cc2c0");
    void setDynaps(int isDynaps) __asm__("FUN_082cc3bc");
    void cancel(signed char count) __asm__("FUN_082cc3dc");

    int m_0[8];
};

struct SScoutRequest {
    short m_number;
    int m_first;
    SRouteWay *m_way;
    int m_order;
    short m_restart;
    short m_newCosts;
    short m_dynaps;
    void (*m_callback)();
    int *m_state;
    short m_isTimed;
    int m_result;
    int m_timeout;
    int (*m_calculate)(SRouteWay *way);
    int m_48;
};

struct SVehicleSettings {
    int m_0[2];
    int m_mode;
};

extern SScoutRequest scoutRequest __asm__("d_09cb0598");
extern CWorkBasket routeWork __asm__("d_09cb0424");
extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern signed char turnAroundCount __asm__("d_09cb88ae");
extern signed char scoutOkCount __asm__("d_09cb88ad");
extern char isFerry __asm__("d_09cb88b3");
extern short requestNumber __asm__("d_09a32e2c");
extern int scoutTimeout __asm__("d_09a32e30");
extern int scoutState __asm__("d_09cb88a4");
extern int currentScout __asm__("d_09cb05d4");
extern SEventLog *scoutLog __asm__("d_09874e64");
extern const unsigned char scoutFlags[] __asm__("d_0945fc38");

extern const char s_turnStart[] __asm__("s_09460908");
extern const char s_notSecond[] __asm__("s_09460920");
extern const char s_noTurnRestart[] __asm__("s_09460934");
extern const char s_tmcRequest[] __asm__("s_09460968");
extern const char s_backgroundRequest[] __asm__("s_09460980");
extern const char s_jamRequest[] __asm__("s_094609a4");
extern const char s_scoutStart[] __asm__("s_094609cc");
extern const char s_start_scout[] __asm__("s_094609e4");
extern const char s_impossible[] __asm__("s_094609f8");
extern const char s_done[] __asm__("s_09460a24");
extern const char s_notDone[] __asm__("s_09460a74");
extern const char s_noCaller[] __asm__("s_094601b4");

void clearNrm(const char *reason) __asm__("FUN_082a1e48");
int requestScout(const char *caller, int scout) __asm__("FUN_082a2f98");
SRouteWay *routeWay(int kind) __asm__("FUN_08ecfe04");
int currentSpeed() __asm__("FUN_0829d4d4");
int currentTimestamp() __asm__("FUN_082b18d8");
int activeScout() __asm__("FUN_082a1ea0");
int zfsc_scout_istmc(int scout) __asm__("FUN_082a2db4");
int zfsc_scout_issct_bg(int scout) __asm__("FUN_082a2e64");
int zfsc_scout_issct1(int scout) __asm__("FUN_082a2dec");
int hasJamDynaps() __asm__("FUN_082b1950");
int isMediumKnown() __asm__("FUN_082a1eb8");
int optimizerState() __asm__("FUN_0829d5f4");
void requestFullGuidance(int full) __asm__("FUN_082b661c");
int isDatabaseFree() __asm__("FUN_082b6e74");
void scoutBroken() __asm__("FUN_08e85b10");
int calcTmcWays(SRouteWay *way) __asm__("FUN_082a189c");
void logEvent(SEventLog *log, const char *text) __asm__("FUN_08e89ac0");
int postScout(SScoutRequest *request) __asm__("FUN_08f338b0");
void raisePriority(const char *cause) __asm__("FUN_082aceb0");
const char *scoutName(int scout) __asm__("FUN_082a2bb0");
void setScout(const char *cause, int scout) __asm__("FUN_082a2bf4");
int zfsc_start_scout(const char *caller, int scout, int isFirst, int kind) __asm__("FUN_082a3080");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline void setScoutRunning(const char *caller)
{
    const char *name = caller;
    if (!name)
        name = s_noCaller;
    int scout = currentScout;
    if (scout < 1 || scout > 24)
        rgTrace(&traceSpeech, s_impossible, name, scoutName(scout), scout);
    else if ((scoutFlags[scout] & 7) != 1)
        rgTrace(&traceWarning, s_impossible, name, scoutName(scout), scout);
    else
        setScout(name, scout + 1);
}

int zfsc_start_scout(const char *caller, int scout, int isFirst, int kind)
{
    int isDynaps = 0;
    if (isFirst)
        clearNrm(s_turnStart);
    else if (kind != 2)
        clearNrm(s_notSecond);
    CWorkBasket work;
    if (!requestScout(caller, scout))
        return 0;
    scoutRequest.m_way = routeWay(0);
    if (isFirst) {
        scoutRequest.m_first = 2;
    } else {
        scoutRequest.m_first = 4;
        if (!currentSpeed())
            scoutRequest.m_first = 2;
        signed char turns = turnAroundCount;
        if ((vehicleSettings->m_mode == 2 ? turns > 0 : turns > 2) || (scoutOkCount > 2 && currentSpeed() > 30)
            || currentSpeed() > 70) {
            scoutRequest.m_first = 6;
            rgTrace(&traceDebug, s_noTurnRestart, turnAroundCount, scoutOkCount);
        }
    }
    if (!isFerry && currentTimestamp() > 1) {
        int previous = activeScout();
        if (zfsc_scout_istmc(previous)) {
            rgTrace(&traceDebug, s_tmcRequest);
            isDynaps = 1;
        } else if (routeWork.hasDynaps() && zfsc_scout_issct_bg(previous)) {
            rgTrace(&traceDebug, s_backgroundRequest);
            isDynaps = 1;
        } else if (hasJamDynaps() && zfsc_scout_issct1(previous)) {
            rgTrace(&traceDebug, s_jamRequest);
            isDynaps = 1;
        }
    }
    scoutRequest.m_order = 0;
    scoutRequest.m_restart = 0;
    scoutRequest.m_newCosts = 0;
    if (isMediumKnown() && isEither(scoutRequest.m_first == 4, scoutRequest.m_first == 6)) {
        CWorkBasket old(1);
        scoutRequest.m_order = 2;
        scoutRequest.m_restart = 1;
        scoutRequest.m_newCosts = 1;
        work.cancel(old.isPending() + 1);
        if (isDynaps)
            isDynaps = old.hasDynaps() ? isDynaps : 0;
    }
    scoutRequest.m_dynaps = isDynaps ? 2 : 0;
    work.setDynaps(isDynaps != 0);
    scoutRequest.m_number = ++requestNumber;
    if (optimizerState() <= 11)
        requestFullGuidance(0);
    int result = -1;
    if (isDatabaseFree() == 1) {
        
        scoutRequest.m_calculate = 0;
        scoutRequest.m_callback = scoutBroken;
        scoutRequest.m_state = &scoutState;
        scoutRequest.m_isTimed = 1;
        scoutRequest.m_result = -3;
        scoutRequest.m_timeout = scoutTimeout;
        short *dynaps = &scoutRequest.m_dynaps;
        if (*dynaps) {
            scoutRequest.m_48 = 0;
            scoutRequest.m_calculate = calcTmcWays;
        }
        logEvent(scoutLog, s_scoutStart);
        postScout(&scoutRequest);
        result = 0;
        work.restart(0);
        raisePriority(s_start_scout);
        setScoutRunning(caller);
        rgTrace(&traceInfo, s_done, caller, isFirst, scoutRequest.m_first, scoutRequest.m_order, scoutRequest.m_restart,
                scoutRequest.m_newCosts, *dynaps);
    } else {
        rgTrace(&traceWarning, s_notDone);
    }
    return result;
}
