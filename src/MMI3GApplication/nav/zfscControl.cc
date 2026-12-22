/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SScoutBasket {
    short m_state;
};

struct STwidRef;
struct SRouteWork;
struct SClosure;

extern SScoutBasket scoutBasket __asm__("d_09cb05cc");
extern signed char nrmFlag __asm__("d_09cb0591");
extern signed char nrmActive __asm__("d_09cb0588");
extern int nrmLevel __asm__("d_09cb058c");
extern int haveReferenceTwid __asm__("d_09cb0594");
extern int currentScout __asm__("d_09cb05d4");
extern SRouteWork routeWork __asm__("d_09cb0424");
extern const char s_noReason[] __asm__("s_0945ff04");
extern const char s_clearNrm[] __asm__("s_0945ff08");
extern const char s_clearClosure[] __asm__("s_09460038");
extern const char s_clearFailed[] __asm__("s_09460048");
extern const char s_noNearestTwid[] __asm__("s_09460080");
extern const char s_setRefFailed[] __asm__("s_094600bc");
extern const char s_noCause[] __asm__("s_094601b4");
extern const char s_scoutInfo[] __asm__("s_09460760");

int timeNow() __asm__("FUN_082ad058");
void waitTicks(int ticks) __asm__("FUN_082ad030");
int readBasket(SScoutBasket *basket) __asm__("FUN_08f33698");
const char *closureName(SClosure *closure) __asm__("FUN_08ed1f7c");
int kdv_clear_staulist(SClosure *closure) __asm__("FUN_08ed1ea4");
STwidRef *kdv_get_nearest_zieltwid() __asm__("FUN_08ecbb20");
int kdv_set_ref_twid(void *destination, STwidRef *twid) __asm__("FUN_08ecb588");
const char *scoutName(int scout) __asm__("FUN_082a2bb0");
void setNrmReason(const char *reason) __asm__("FUN_082a2368");
int isWorkPending(SRouteWork *work) __asm__("FUN_082a17f8");
void cancelWork(SRouteWork *work, int mode) __asm__("FUN_082cc3dc");
void restartWork(SRouteWork *work, int mode) __asm__("FUN_082cc2c0");

void clearNrm(const char *reason) __asm__("FUN_082a1e48");
int waitForScout(int timeout) __asm__("FUN_082a1ed0");
int zfsc_clear_sperr(SClosure *closure) __asm__("FUN_082a20e4");
void zfsc_calc_ref_zieltwid(void *destination) __asm__("FUN_082a215c");
void leaveNrm(int level, const char *reason) __asm__("FUN_082a23ac");
void setScout(const char *cause, int scout) __asm__("FUN_082a2bf4");

void clearNrm(const char *reason)
{
    if (nrmFlag) {
        nrmFlag = 0;
        nrmActive = 0;
        nrmLevel = -1;
        rgTrace(&traceInfo, s_clearNrm, reason ? reason : s_noReason);
    }
}

int waitForScout(int timeout)
{
    int start = timeNow();
    while (1) {
        if (!readBasket(&scoutBasket) && scoutBasket.m_state != 13)
            return 0;
        if (timeout >= 0 && timeNow() - start >= timeout)
            return -1;
        waitTicks(10);
    }
}

int zfsc_clear_sperr(SClosure *closure)
{
    rgTrace(&traceDebug, s_clearClosure, closureName(closure));
    int error = kdv_clear_staulist(closure);
    if (error < 0)
        rgTrace(&traceWarning, s_clearFailed, error, closureName(closure));
    return error;
}

void zfsc_calc_ref_zieltwid(void *destination)
{
    STwidRef *twid = kdv_get_nearest_zieltwid();
    haveReferenceTwid = (int)twid;
    if (!twid)
        rgTrace(&traceDebug, s_noNearestTwid);
    else if (kdv_set_ref_twid(destination, twid) < 0)
        rgTrace(&traceError, s_setRefFailed);
}

void leaveNrm(int level, const char *reason)
{
    if (nrmLevel > level) {
        setNrmReason(reason);
        clearNrm(reason);
        if (isWorkPending(&routeWork)) {
            cancelWork(&routeWork, 0);
            restartWork(&routeWork, 3);
        }
    }
}

void setScout(const char *cause, int scout)
{
    if (scout != currentScout) {
        rgTrace(&traceInfo, s_scoutInfo, cause ? cause : s_noCause, scoutName(currentScout), scoutName(scout));
    }
    currentScout = scout;
}
