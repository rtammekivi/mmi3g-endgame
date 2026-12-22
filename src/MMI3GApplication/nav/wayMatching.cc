/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CWayWalkC1EPv=0x08eccb5c _ZN8CWayWalkD1Ev=0x08eccc4c */
#include "CRGRouteList.h"
#include "rgTrace.h"

class CWayWalk {
public:
    CWayWalk(void *way);
    ~CWayWalk();

    int isAtEnd() __asm__("FUN_08eccdd8");
    int next() __asm__("FUN_08ecd28c");

    char m_0[888];
};

extern const char s_onXy[] __asm__("s_09463e7c");

CRGRouteList *routeList() __asm__("FUN_0829908c");
void *routeWay(int kind) __asm__("FUN_08ecfe04");
int restDistance(CRGRouteList *list) __asm__("FUN_082974e4");
int lastDistance() __asm__("FUN_0829e550");
int isSameWay(int first, int last, int limit, int kind) __asm__("FUN_0829c978");
int zf_offroad_onxy(int distance) __asm__("FUN_082b4288");

int isSameWay(int first, int last, int limit, int kind)
{
    if (first > last)
        return 1;
    int result = 0;
    short count = 0;
    CWayWalk walk(routeWay(kind));
    int isFound = 0;
    while (!walk.isAtEnd() && count < limit) {
        count++;
        int id = walk.next();
        if (id == routeList()->elementId(first)) {
            isFound = 1;
            first++;
            if (first > last) {
                result = isFound;
                break;
            }
        } else if (isFound) {
            break;
        }
    }
    return result;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

int zf_offroad_onxy(int distance)
{
    int limit = restDistance(routeList());
    if (limit < 0) {
        limit = lastDistance();
        if (limit < 0)
            limit = 0;
    }
    if (limit > 10000)
        limit += 5000;
    else if (limit > 2000)
        limit = limit * 3 / 2;
    else if (limit > 500)
        limit = limit * 2;
    else
        limit = limit * 5 / 2;
    if (isEither(distance <= 199, limit > distance)) {
        rgTrace(&traceInfo, s_onXy, distance, limit);
        return limit;
    }
    return 0;
}
