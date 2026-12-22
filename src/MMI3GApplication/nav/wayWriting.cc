/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "rgTrace.h"

struct CRouteWay;

extern int currentElement __asm__("d_09cafe60");
extern int currentOffset __asm__("d_09cafe58");
extern int guidancePhase __asm__("d_09cb8888");
extern int savedDistance __asm__("d_09cb8884");
extern int freeDistance __asm__("d_09cb887c");

extern const char s_seekFailed[] __asm__("s_094629e4");
extern const char s_cacheFailed[] __asm__("s_09462a04");
extern const char s_wrongTwid[] __asm__("s_09462a3c");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int checkWay(CRouteWay *way) __asm__("FUN_08ecce40");
CRouteWay *routeWay(int kind) __asm__("FUN_08ecfe04");
void copyWay(CRouteWay *way, CRouteWay *source) __asm__("FUN_08eccb5c");
int seekWay(CRouteWay *way, int position) __asm__("FUN_08ecccf4");
void setWayOffset(CRouteWay *way, int offset) __asm__("FUN_08ecd358");
void setStartPosition(CRouteWay *way, int distance) __asm__("FUN_08ecce90");
int updateWayCache(CRouteWay *way) __asm__("FUN_08ecf93c");
int segmentsAhead() __asm__("FUN_082acc14");
int currentTwid(CRouteWay *way) __asm__("FUN_08ecd214");
int writeWayPosition(CRouteWay *way) __asm__("FUN_082b04d0");

int writeWayPosition(CRouteWay *way)
{
    if (checkWay(way) < 0)
        copyWay(way, routeWay(3));
    if (seekWay(way, currentElement)) {
        rgTrace(&traceSpeech, s_seekFailed);
        return -1;
    }
    setWayOffset(way, currentOffset);
    if (guidancePhase == 3)
        setStartPosition(way, savedDistance);
    else if (guidancePhase == 2)
        setStartPosition(way, freeDistance);
    if (updateWayCache(way)) {
        rgTrace(&traceError, s_cacheFailed);
        return -2;
    }
    if (segmentsAhead() > 0) {
        const int *element = &currentElement;
        int twid = currentTwid(way);
        if (currentElement || !routeList()->isEnd(0)) {
            if (twid != routeList()->elementId(*element)) {
                rgTrace(&traceSpeech, s_wrongTwid, routeList()->elementId(*element), twid);
                return -3;
            }
        }
    }
    return 0;
}
