/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CTmcRouteWriteLockC1Ei=0x08262028 _ZN18CTmcRouteWriteLockD1Ev=0x08262058 _ZN11CTmcNavLockC1Ev=0x082621f0 _ZN15CTmcRouteBudgetC1Eii=0x08262228 _ZN13CTmcRouteListC1ERKS_=0x08265868 _ZN13CTmcRouteListD1Ev=0x08261f44 */
#pragma interface
#include "CTmcRoadExpansion.h"
#include "tmcLogic.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcRoutePosition {
    int m_position;
    int m_4[221];
};

int navLock(int mode) __asm__("FUN_0827275c");

class CTmcNavLock {
public:
    CTmcNavLock();
    ~CTmcNavLock()
    {
        if (m_isMissed)
            navLock(m_isMissed);
    }

private:
    const bool m_isMissed;
};

class CTmcRouteBudget : public CTmcPathFilter {
public:
    CTmcRouteBudget(int start, int duration);

private:
    int m_start;
    int m_duration;
    unsigned m_interrupts;
    unsigned m_steps;
};

extern const char textRecalculate[] __asm__("s_0942f930");
extern const char textInterrupted[] __asm__("s_0942f954");
extern const char textExpanded[] __asm__("s_0942f974");
extern const char textPassed[] __asm__("s_0942f988");
extern const char textArrival[] __asm__("s_0942f99c");
extern STmcRoutePosition tmcRoutePosition __asm__("d_09c90bc8");
extern CTmcRoadExpansion *tmcRoadExpansion __asm__("d_09a32c00");
extern int tmcRouteCheckCounter __asm__("d_09c90f44");
extern int tmcRouteHadDestination __asm__("d_09c90f40");
extern int tmcRouteReportedAdded __asm__("d_09c90f94");
extern int tmcRouteReportedAhead __asm__("d_09c90f98");
extern int tmcRouteReportTime __asm__("d_09c90f9c");

int tmcRouteStart(unsigned *events, int changes) __asm__("FUN_0826331c");
int tmcRouteReadPosition(STmcRoutePosition *position) __asm__("FUN_08262a1c");
int tmcRouteGetNewCounts(int *added, int *ahead) __asm__("FUN_082629ac");
unsigned tmcRouteTakeChanges() __asm__("FUN_082621c4");
void tmcRouteForget() __asm__("FUN_08262a78");
void tmcRouteStopDebug() __asm__("FUN_0826296c");
int tmcMarkMessage(int message, int isNew) __asm__("FUN_0826219c");
int tmcLockMessages(int timeout) __asm__("FUN_0824fb24");
void tmcUnlockMessages() __asm__("FUN_0824fb40");
int tmcMessageCount() __asm__("FUN_08256d2c");
int tmcIsQuiet() __asm__("FUN_082616e0");
int tmcRouteRelevance(const STmcRoutePosition *position) __asm__("FUN_0824d38c");
int tmcRouteReport(const STmcRoutePosition *position, int isNew) __asm__("FUN_0824d4ac");
int navHasDestination() __asm__("FUN_0825f94c");
int navDestinationIsReached(int *destination) __asm__("FUN_08ea78a0");
int navPositionState(int position) __asm__("FUN_08ecd79c");
unsigned navRouteFlags(const STmcRoutePosition *position) __asm__("FUN_08ecf5e4");
void navInitRoutePosition(STmcRoutePosition *position) __asm__("FUN_08ecdb84");
void navClearRoutePosition(STmcRoutePosition *position) __asm__("FUN_08eccc1c");
int navReadRoutePosition(STmcRoutePosition *position) __asm__("FUN_08ecce40");
int navRouteSegment(const STmcRoutePosition *position) __asm__("FUN_08eccd98");

static inline int isRouteLimited()
{
    CTmcNavLock lock;
    return (navRouteFlags(&tmcRoutePosition) >> 1) & 1;
}

static inline int isArrived()
{
    return navPositionState(tmcRoutePosition.m_position) & 2;
}

static inline int nextMessage(CTmcRouteList *list, int *message, unsigned long long *mask, int position)
{
    return list->nextMessage(message, mask, position, -1LL);
}

static inline int routePosition(int position)
{
    return position;
}

static inline int isRouteReported(unsigned state)
{
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 9:
        return 0;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return 1;
    }
    return 0;
}

unsigned tmcRouteWork(unsigned events) __asm__("FUN_082633d4");
unsigned tmcRouteWork(unsigned events)
{
    STmcRoutePosition position;
    int start = navTime();
    unsigned result = events & 12;
    int wait = 0;
    int duration = 10;
    events &= ~12;
    if (!(events & 0x2aaaa)) {
        duration = 25;
        wait = 10;
        if (!events) {
            duration = 100;
            wait = 25;
        }
    }
    CTmcRouteWriteLock lock(wait);
    if (!lock.isLocked())
        return result;
    if (!tmcRouteRecalculate) {
        int counter = tmcDbmCheckCounter();
        if (counter >= 0 && counter != tmcRouteCheckCounter) {
            navTrace(&tmcInfo, textRecalculate);
            tmcRouteRecalculate = true;
        }
    }
    if (tmcRouteRecalculate) {
        tmcRouteSetState(0);
        tmcRouteRecalculate = false;
        tmcRouteStopDebug();
    }
    result = 0;
    unsigned state = tmcRouteStateStep();
    unsigned previous = !state;
    unsigned rounds = 0;
    while (isBoth(rounds <= 15, previous != state)) {
        switch (state) {
        case 0: {
            navClearRoutePosition(&tmcRoutePosition);
            tmcRouteResetCounters();
            tmcRouteList->clear();
            int counter = tmcDbmCheckCounter();
            if (counter >= 0)
                tmcRouteCheckCounter = counter;
            tmcRouteSetState(1);
            break;
        }
        case 1:
            if (tmcRouteReadPosition(&tmcRoutePosition) > 0) {
                if (tmcConfig->m_checksDestination) {
                    int destination;
                    if (!navDestinationIsReached(&destination)) {
                        tmcRouteSetState(3);
                    } else if (!isArrived()) {
                        tmcRouteSetState(3);
                    } else {
                        navClearRoutePosition(&tmcRoutePosition);
                        break;
                    }
                }
                tmcRouteSetState(3);
            }
            break;
        case 2:
            tmcRouteResetCounters();
            tmcRouteList->clear();
            tmcRouteForget();
            tmcRouteSetState(3);
            break;
        case 3:
            if (tmcRouteReadPosition(&tmcRoutePosition) < 0) {
                tmcRouteSetState(1);
            } else {
                tmcRouteCheckCounter = tmcDbmCheckCounter();
                tmcRouteResetCounters();
                tmcRouteList->forgetUsed();
                tmcRouteList->table()->clear();
                tmcRouteReport(&tmcRoutePosition, 1);
                tmcRouteSetState(4);
            }
            break;
        case 4:
            if (tmcRouteStart(&result, 0)) {
                tmcRouteHadDestination = navHasDestination();
                if (tmcRouteHadDestination) {
                    tmcRoutePaused = true;
                    tmcRouteReportTime = 0;
                    tmcRoadExpansion->reset();
                    tmcRouteSetState(5);
                }
            }
            break;
        case 5:
            if (tmcRouteStart(&result, 1)) {
                tmcRoadExpansion->m_isLimited = isRouteLimited();
                if (tmcRoadExpansion) {
                    CTmcRouteBudget budget(start, duration);
                    CTmcNavLock navigation;
                    switch (tmcRoadExpansion->expand((CTmcPath *)&tmcRoutePosition, &budget)) {
                    case 0:
                        navTrace(&tmcInfo, textInterrupted, tmcRoadExpansion->m_segment, navTime());
                        break;
                    case -1:
                    case 1:
                    case 2:
                        tmcRouteSetState(7);
                        break;
                    case 3:
                        tmcRouteSetState(7);
                        navTrace(&tmcInfo, textExpanded, tmcRouteList->table()->pendingCount());
                        break;
                    }
                }
            }
            break;
        case 6:
            tmcRouteStopDebug();
            tmcRouteResetCounters();
            tmcRouteSetState(7);
            tmcRouteList->restart();
            break;
        case 7:
            if (tmcRouteStart(&result, 2) && tmcMessageCount() > 0) {
                if (!tmcRouteList->isEmpty() && tmcRouteList->isPending() && tmcLockMessages(10)) {
                    CTmcRouteList copy(*tmcRouteList);
                    copy.deactivate();
                    if (copy.updateAll(64))
                        tmcRouteList->copyMessages(&copy);
                    tmcUnlockMessages();
                }
                if (!tmcRoutePaused || tmcRouteList->table()->firstPending() < 0) {
                    tmcRoutePaused = false;
                    tmcRouteSetState(8);
                }
            }
            break;
        case 8:
            if (tmcRouteStart(&result, 2)) {
                int isFinished = tmcRoadExpansion->isFinished();
                tmcRouteList->commit();
                if (tmcRouteList->isEmpty()) {
                    if (isFinished)
                        tmcRouteSetState(5);
                    else
                        tmcRouteSetState(9);
                } else {
                    navInitRoutePosition(&position);
                    if (navReadRoutePosition(&position) >= 0) {
                        int segment = navRouteSegment(&position);
                        if (segment >= 0 && tmcRouteList->adjust(segment))
                            navTrace(&tmcDebug, textPassed, tmcRouteList->table()->m_dropped, segment);
                    }
                    if (isFinished && tmcRoadExpansion->hasNext())
                        tmcRouteSetState(5);
                    else if (tmcRouteList->isPending())
                        tmcRouteSetState(7);
                }
            }
            break;
        case 9:
            tmcRouteStart(&result, 1);
            break;
        }
        rounds++;
        previous = state;
        state = tmcRouteStateStep();
    }
    lock.unlock();
    if ((unsigned)(tmcRouteStateStep() - 5) <= 2)
        result |= 4;
    unsigned changes = tmcRouteTakeChanges();
    if (changes) {
        if ((changes >> 1) & 1)
            tmcRouteResetCounters();
        int message;
        unsigned long long mask;
        for (int next = nextMessage(tmcRouteList, &message, &mask, -1); message > 0;
             next = routePosition(tmcRouteList->nextMessage(&message, &mask, next, -1LL)))
            tmcMarkMessage(message, 1);
    }
    if (isRouteReported(tmcRouteStateStep())) {
        navInitRoutePosition(&position);
        if (navReadRoutePosition(&position) >= 0) {
            int added;
            int ahead;
            int reason;
            int isNear = 0;
            if (!tmcRouteGetNewCounts(&added, &ahead)) {
                added = -1;
                ahead = -1;
            }
            switch (tmcRouteRelevance(&position)) {
            case 1:
                reason = 2;
                break;
            case 2:
                if (tmcRouteReportedAdded != added || tmcRouteReportedAhead != ahead)
                    reason = 4;
                else
                    reason = 0;
                isNear = 1;
                break;
            default:
                reason = 0;
                break;
            }
            if (!tmcIsQuiet()) {
                int elapsed = navTime() - tmcRouteReportTime;
                if (isNear ? elapsed > 1000 : elapsed > 6000)
                    reason |= 1;
            }
            if (reason) {
                navTrace(&tmcInfo, textArrival, tmcRouteReport(&position, 0), reason);
                tmcRouteReportTime = navTime();
                tmcRouteReportedAdded = added;
                tmcRouteReportedAhead = ahead;
            }
        }
    }
    return result;
}
