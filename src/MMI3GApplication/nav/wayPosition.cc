/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "rgTrace.h"

struct CRouteWay;

struct SPhaseState {
    int m_phase;
    int m_4[2];
    int m_offset;
};

extern SPhaseState phaseState __asm__("d_09cb8888");
extern const char s_endError[] __asm__("s_094629b4");

CRGRouteList *routeList() __asm__("FUN_0829908c");
unsigned int wayFlags(CRouteWay *way) __asm__("FUN_08ecd8c4");
int drivenDistance(CRGRouteList *list) __asm__("FUN_08297408");
int lastDriven() __asm__("FUN_0829e538");
int endPosition(CRouteWay *way) __asm__("FUN_08ecd468");
void clearEnd(CRouteWay *way) __asm__("FUN_08ecd430");
int setEndPosition(CRouteWay *way, int distance) __asm__("FUN_08ecfd4c");
int restDistance(CRGRouteList *list) __asm__("FUN_082974e4");
int lastDistance() __asm__("FUN_0829e550");
int startPosition(CRouteWay *way) __asm__("FUN_08ecd3fc");
void setStartPosition(CRouteWay *way, int distance) __asm__("FUN_08ecce90");
int updateWayPositions(CRouteWay *way) __asm__("FUN_082b032c");

int updateWayPositions(CRouteWay *way)
{
    int isChanged = 0;
    int isFixed = wayFlags(way) & 2;
    if (isFixed)
        return 0;
    int end = drivenDistance(routeList());
    if (end < 0) {
        end = lastDriven();
        if (end < 0)
            end = 0;
    }
    end += phaseState.m_offset;
    if (end < 0)
        end = 0;
    int current = endPosition(way);
    if (current - 5 > end || end > current + 5) {
        if (!end) {
            clearEnd(way);
            isChanged = 1;
        } else {
            int error = setEndPosition(way, end);
            if (error)
                rgTrace(&traceWarning, s_endError, end, error);
            else
                isChanged = 1;
        }
    }
    int start = restDistance(routeList());
    if (start < 0) {
        start = lastDistance();
        if (start < 0)
            start = 0;
    }
    current = startPosition(way);
    if (current - 5 > start || start > current + 5) {
        setStartPosition(way, start);
        isChanged = 1;
    }
    return isChanged;
}
