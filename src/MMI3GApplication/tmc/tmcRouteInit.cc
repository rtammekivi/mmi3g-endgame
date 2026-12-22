/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: atexit=0x0804bfac _ZN14CTmcRouteTableC1Ev=0x082667e8 _ZN14CTmcRouteTableD1Ev=0x08261f04 _ZN17CTmcRouteObserverC1Ev=0x08263db0 _ZN13CTmcRouteListC1EP14CTmcRouteTableP17CTmcRouteObserver=0x08265834 _ZN13CTmcRouteListD1Ev=0x08261f44 _ZN17CTmcRoadExpansionC1EP13CTmcRouteList=0x08266cf8 _ZGVZ12tmcInitRouteiiE5table=0x09c90f64 _ZZ12tmcInitRouteiiE5table=0x09c90fa0 _ZGVZ12tmcInitRouteiiE8observer=0x09c90f5c _ZZ12tmcInitRouteiiE8observer=0x09c99ff4 _ZGVZ12tmcInitRouteiiE4list=0x09c90f54 _ZZ12tmcInitRouteiiE4list=0x09c99ff8 _ZGVZ12tmcInitRouteiiE9expansion=0x09c90f4c _ZZ12tmcInitRouteiiE9expansion=0x09c9a11c __tcf_0=0x08263d94 __tcf_1=0x08263dc8 */
#pragma interface
#include "CTmcRoadExpansion.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcRoutePosition;

extern const char textLockFailed[] __asm__("s_0942f9ac");
extern const char textState[] __asm__("s_0942f9c8");
extern STmcRoutePosition tmcRoutePosition __asm__("d_09c90bc8");
extern CTmcRoadExpansion *tmcRoadExpansion __asm__("d_09a32c00");
extern int tmcRouteUsers __asm__("d_09a32bfc");
extern int tmcRouteCheckCounter __asm__("d_09c90f44");
extern int tmcRouteDebug __asm__("d_09c90bc0");
extern int tmcRouteHadDestination __asm__("d_09c90f40");

int tmcInitRouteLock() __asm__("FUN_082620d8");
void tmcRouteForget() __asm__("FUN_08262a78");
int navHasDestination() __asm__("FUN_0825f94c");
void navClearRoutePosition(STmcRoutePosition *position) __asm__("FUN_08eccc1c");

int tmcInitRoute(int isRestarted, int keepsMessages) __asm__("FUN_08263de4");
int tmcInitRoute(int isRestarted, int keepsMessages)
{
    static CTmcRouteTable table;
    static CTmcRouteObserver observer;
    static CTmcRouteList list(&table, &observer);
    static CTmcRoadExpansion expansion(&list);
    tmcRouteList = &list;
    tmcRoadExpansion = &expansion;
    tmcRouteUsers = 0;
    int result = 0;
    if (!isRestarted) {
        if (!tmcInitRouteLock()) {
            result = -1;
            navTrace(&tmcError, textLockFailed);
        }
    } else {
        if (!keepsMessages)
            tmcRouteForget();
        tmcRouteRecalculate = false;
        tmcRoutePaused = false;
        tmcRouteCheckCounter = tmcDbmCheckCounter();
        tmcRouteState = 0;
        navTrace(&tmcInfo, textState, tmcRouteStateName(0));
        tmcRouteDebug = 0;
        tmcRouteHadDestination = navHasDestination();
        navClearRoutePosition(&tmcRoutePosition);
        tmcRouteResetCounters();
        tmcRouteList->clear();
    }
    return result;
}
