/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CTmcRouteReadLockC1Ei=0x08262144 _ZN17CTmcRouteReadLockD1Ev=0x08262174 _ZN18CTmcRouteWriteLockC1Ei=0x08262028 _ZN18CTmcRouteWriteLockD1Ev=0x08262058 */
#pragma interface
#include "tmcRoute.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textStateChange[] __asm__("s_0942f914");
extern const char textChanged[] __asm__("s_0942f908");
extern const char textUnchanged[] __asm__("s_0942f910");

enum { TmcRouteSearching = 4 };

struct STmcRoutePosition;

class CTmcRouteBudget {
public:
    virtual bool mayContinue() __asm__("FUN_08262264");

private:
    int m_4;
    int m_start;
    int m_duration;
    unsigned m_interrupts;
    unsigned m_steps;
};

extern STmcRoutePosition tmcRoutePosition __asm__("d_09c90bc8");
extern int tmcRouteDebug __asm__("d_09c90bc0");
extern int tmcRouteLock __asm__("d_09c90f8c");

int tmcRouteTryLock(int milliseconds) __asm__("FUN_082620fc");
int navTryLock(int *lock, int milliseconds) __asm__("FUN_08e8940c");
int tmcRouteShownLevel() __asm__("FUN_082622f0");
int tmcRouteReadPosition(STmcRoutePosition *position) __asm__("FUN_08262a1c");
int tmcRouteStart(unsigned *events, int changes) __asm__("FUN_0826331c");
int navHasDestination() __asm__("FUN_0825f94c");

int tmcRouteTryLock(int milliseconds)
{
    if (navTryLock(&tmcRouteLock, milliseconds) >= 0)
        return true;
    return false;
}

bool CTmcRouteBudget::mayContinue()
{
    if (++m_steps > 255)
        return false;
    if (tmcRouteHasWaiters() && ++m_interrupts > 5)
        return false;
    if (navTime() - m_start > m_duration)
        return false;
    return true;
}

int tmcRouteShownLevel()
{
    int level = 0;
    switch (tmcRouteState) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        level = 0;
        break;
    case 6:
        level = tmcRoutePaused ? 0 : 1;
        break;
    case 7:
        level = tmcRoutePaused ? 0 : 2;
        break;
    case 8:
        level = 2;
        break;
    case 9:
        level = 2;
        break;
    }
    return level;
}

int tmcRouteWarningLevel(unsigned state)
{
    int level = 0;
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        level = 0;
        break;
    case 5:
        level = 1;
        break;
    case 6:
        level = 1;
        break;
    case 7:
        level = 2;
        break;
    case 8:
        level = 2;
        break;
    case 9:
        level = 0;
        break;
    }
    return level;
}

void tmcRouteSetState(unsigned state)
{
    if (state != tmcRouteState) {
        int changed = 0;
        if (tmcRouteList->isUsed() && tmcRouteWarningLevel(tmcRouteState) != tmcRouteWarningLevel(state))
            changed = 1;
        navTrace(&tmcInfo, textStateChange, tmcRouteStateName(tmcRouteState), tmcRouteStateName(state),
                 changed ? textChanged : textUnchanged);
        tmcRouteState = state;
        if (changed && !tmcRouteIsActive()) {
            tmcRouteResetCounters();
            CTmcRouteWriteLock lock(10);
            if (lock.isLocked())
                tmcRouteCounters.m_deleted++;
        }
    }
}

int tmcRouteStart(unsigned *events, int changes)
{
    int found = tmcRouteReadPosition(&tmcRoutePosition);
    if (found < 0) {
        if (found == -2 && tmcRouteStateStep() > 3)
            tmcRouteSetState(2);
        else
            tmcRouteSetState(1);
        return 0;
    }
    if (found > 0) {
        tmcRouteSetState(found > 1 ? 2 : 3);
        *events |= TmcRouteSearching;
        return 0;
    }
    if (changes > 0 && !navHasDestination()) {
        tmcRouteSetState(4);
        *events |= TmcRouteSearching;
        return 0;
    }
    if (changes > 1 && tmcRouteDebug) {
        tmcRouteSetState(6);
        *events |= TmcRouteSearching;
        return 0;
    }
    return 1;
}
