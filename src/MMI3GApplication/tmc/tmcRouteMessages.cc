/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CTmcRouteReadLockC1Ei=0x08262144 _ZN17CTmcRouteReadLockD1Ev=0x08262174 _ZN18CTmcRouteWriteLockC1Ei=0x08262028 _ZN18CTmcRouteWriteLockD1Ev=0x08262058 __ashldi3=0x08048cec */
#pragma interface
#include "tmcRoute.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textRenameBusy[] __asm__("s_0942f8a8");
extern const char textChangeBusy[] __asm__("s_0942f8c0");
extern const char textDeleteBusy[] __asm__("s_0942f8d8");
extern const char textNewBusy[] __asm__("s_0942f8f0");

int tmcRouteGetCounts(int *added, int *addedAhead) __asm__("FUN_08262b8c");
int tmcRouteGetNewCounts(int *added, int *ahead) __asm__("FUN_082629ac");
void tmcRouteCountMessages(unsigned long long messages, int *all, int *ahead) __asm__("FUN_08262a98");
int tmcRouteHasChanges() __asm__("FUN_08262c00");
int tmcRouteRenameMessage(int event, int message, int renamed) __asm__("FUN_08262cbc");
int tmcRouteChangeMessage(int event, int message, int change) __asm__("FUN_08262d84");
int tmcRouteDeleteMessage(int event, int message) __asm__("FUN_08262e4c");
int tmcRouteNewMessage(int event, int message, int change, int valid) __asm__("FUN_08262eec");
void navLock(int milliseconds) __asm__("FUN_0827275c");
int navTryLock() __asm__("FUN_08272798");

struct CTmcNavLock {
    void acquire() __asm__("FUN_082621f0");

    bool m_isMissed;
};

void CTmcNavLock::acquire()
{
    if (!navTryLock())
        navLock(30);
    else
        m_isMissed = false;
}

int tmcRouteGetNewCounts(int *added, int *ahead)
{
    if (added || ahead) {
        CTmcRouteReadLock lock(10);
        if (lock.isLocked()) {
            if (added)
                *added = tmcRouteCounters.m_addedAhead + tmcRouteCounters.m_addedAheadBefore;
            if (ahead)
                *ahead = tmcRouteCounters.m_deletedAhead;
            return 1;
        }
    }
    return 0;
}

static inline int hasWork(int *all, int *ahead, unsigned long long messages)
{
    return (all || ahead) && messages;
}

void tmcRouteCountMessages(unsigned long long messages, int *all, int *ahead)
{
    CTmcRouteWriteLock lock(10);
    if (lock.isLocked()) {
        for (unsigned i = 0; hasWork(all, ahead, messages) && i < 64; i++) {
            unsigned long long bit = 1ULL << i;
            if (bit & messages) {
                if (all) {
                    ++*all;
                    all = 0;
                }
                if (ahead && tmcRouteList->isDelayed(i)) {
                    ++*ahead;
                    ahead = 0;
                }
                messages &= ~bit;
            }
        }
    }
}

int tmcRouteGetCounts(int *added, int *addedAhead)
{
    if (added || addedAhead) {
        CTmcRouteReadLock lock(10);
        if (lock.isLocked()) {
            if (added)
                *added = tmcRouteCounters.m_added + tmcRouteCounters.m_addedBefore;
            if (addedAhead)
                *addedAhead = tmcRouteCounters.m_deleted + tmcRouteCounters.m_changed;
            return 1;
        }
    }
    return 0;
}

int tmcRouteHasChanges()
{
    int changes = -1;
    if (tmcRouteList) {
        CTmcRouteReadLock lock(10);
        if (lock.isLocked())
            changes = tmcRouteList->hasDelays();
    }
    return changes;
}

int tmcRouteRenameMessage(int event, int message, int renamed)
{
    int result = 0;
    if (event && tmcRouteIsActive() && tmcRouteList && tmcRouteList->isUsed()) {
        CTmcRouteWriteLock lock(10);
        if (!lock.isLocked()) {
            navTrace(&tmcInfo, textRenameBusy);
            tmcRouteRecalculate = true;
            result = -1;
        } else {
            int index = tmcRouteList->find(message, 1);
            if (index >= 0) {
                result = tmcRouteList->rename(index, renamed);
                result = result >= 0 ? 0 : -1;
            }
        }
    }
    return result;
}

int tmcRouteChangeMessage(int event, int message, int change)
{
    int result = 0;
    if (event && tmcRouteIsActive() && tmcRouteList && tmcRouteList->isUsed()) {
        CTmcRouteWriteLock lock(10);
        if (!lock.isLocked()) {
            navTrace(&tmcInfo, textChangeBusy);
            tmcRouteRecalculate = true;
        } else if (tmcRouteList->find(message, 1) >= 0) {
            result = tmcRouteList->update(message, (const STmcMessageData *)change);
            result = result >= 0 ? 0 : -1;
        }
    }
    return result;
}

int tmcRouteDeleteMessage(int event, int message)
{
    int result = 0;
    if (tmcRouteIsActive() && tmcRouteList && tmcRouteList->isUsed()) {
        CTmcRouteWriteLock lock(10);
        if (!lock.isLocked()) {
            navTrace(&tmcInfo, textDeleteBusy);
            tmcRouteRecalculate = true;
            result = -1;
        } else {
            tmcRouteList->remove(message);
        }
    }
    return result;
}

static inline int isWanted(int event, int valid)
{
    return event && valid;
}

int tmcRouteNewMessage(int event, int message, int change, int valid)
{
    int result = 0;
    if (isWanted(event, valid) && tmcRouteIsActive() && tmcRouteList && !tmcRouteList->isEmpty()) {
        CTmcRouteWriteLock lock(10);
        if (!lock.isLocked()) {
            navTrace(&tmcInfo, textNewBusy);
            tmcRouteRecalculate = true;
            result = -1;
        } else {
            result = tmcRouteList->update(message, (const STmcMessageData *)change);
            result = result >= 0 ? 0 : -1;
        }
    }
    return result;
}
