/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGuidanceLockC1EP14SGuidanceState=0x082c1e9e _ZN13CGuidanceLockD1Ev=0x082c1eae */
#include "CRGRouteList.h"

struct SGuidanceState;

class CGuidanceLock {
public:
    CGuidanceLock(SGuidanceState *state);
    ~CGuidanceLock();

    int isGuiding() __asm__("FUN_082c1f38");

    SGuidanceState *m_state;
};

struct SRouteMatch {
    char m_0[200];
    unsigned int m_target;
    int m_204;
    int m_routeNumber;
};

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern int currentDistance __asm__("d_09cafe54");
extern short startCategory __asm__("d_09cb86e6");
extern short currentCategory __asm__("d_09cb86e4");
extern int categoryStart __asm__("d_09cb86e0");
extern int categoryChange __asm__("d_09cb86dc");
extern int currentElement __asm__("d_09cafe60");

int optimizerState() __asm__("FUN_0829d5f4");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int routeTarget(CRGRouteList *list) __asm__("FUN_082973a4");
int routeNumber(CRGRouteList *list) __asm__("FUN_08297408");

int isRouteActive() __asm__("FUN_08299644");
int isSameRoute(const SRouteMatch *match) __asm__("FUN_082996b4");
int isRouteStart() __asm__("FUN_08299b04");
void watchCategory() __asm__("FUN_082b8050");

int isRouteActive()
{
    int active = 0;
    CGuidanceLock lock(&guidanceState);
    if (optimizerState() > 5 && lock.isGuiding() && routeTarget(routeList()))
        active = 1;
    return active;
}

int isSameRoute(const SRouteMatch *match)
{
    int same = 0;
    if (match->m_target == (routeTarget(routeList()) & 0xffff7ffe) && match->m_routeNumber == routeNumber(routeList()))
        same = 1;
    return same;
}

int isRouteStart()
{
    int start = 0;
    CGuidanceLock lock(&guidanceState);
    if (lock.isGuiding() && currentDistance - routeNumber(routeList()) <= 199 && routeNumber(routeList()) != -1)
        start = 1;
    return start;
}

void watchCategory()
{
    if (optimizerState() <= 5)
        return;
    if (startCategory == -1) {
        int category = routeList()->category(0);
        startCategory = category;
        if (category == -1)
            return;
    }
    if (optimizerState() == 12 && currentElement > 31) {
        int index = currentElement - 32;
        int category = routeList()->category(index);
        if (category != -1 && currentCategory != category) {
            currentCategory = category;
            if (index - categoryStart > 127 && startCategory != category)
                categoryChange = index;
        }
    }
}
