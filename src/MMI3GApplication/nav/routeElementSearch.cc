/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "rgTrace.h"

struct SRouteEntry {
    int m_twid;
    char m_isForward;
    char m_mode;
    int m_offset;
    int m_12[2];
    int m_distance;
    int m_24[3];
};

struct SStartSearch {
    int m_0[5];
    SRouteEntry m_entries[8];
};

struct SManeuver {
    int m_0[159];
    int m_route;
    int m_640;
    int m_phase;
};

struct SGuidanceData {
    int m_0;
    const SManeuver *m_maneuver;
};

struct SRouteOptions {
    int m_0[2];
    int m_isWide;
};

extern SStartSearch startSearch __asm__("d_09caff08");
extern const SRouteEntry routeEntries[] __asm__("d_09caff1c");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern int positionMode __asm__("d_09cafd3c");
extern int highestElement __asm__("d_09cafe5c");
extern short solutionCount __asm__("d_09cafed4");
extern const char s_notLoaded[] __asm__("s_0945dd68");

CRGRouteList *routeList() __asm__("FUN_0829908c");
SRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
int lastId(CRGRouteList *list, int index) __asm__("FUN_082975d0");
int isTurn(const SManeuver *maneuver) __asm__("FUN_0828b578");
int checkElement(const SRouteEntry *entry, int index, int twid, int distance) __asm__("FUN_082d3214");
void setElement(int isExact, int index, int offset) __asm__("FUN_0829ca38");
void readCurrentSegment(int id) __asm__("FUN_0829c7cc");
int zfso_suche_so_auf_weg(int isWide, int isExact) __asm__("FUN_0829cba4");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int zfso_suche_so_auf_weg(int isWide, int isExact)
{
    if (positionMode != 4)
        return 5;
    int range = 50;
    if (routeOptions()->m_isWide)
        range = 500;
    if (isWide)
        range = 500;
    int isNotLoaded = 0;
    int first = highestElement;
    int last = first + range;
    int isRestarted = 0;
    for (;;) {
        int distance = startSearch.m_entries[0].m_distance + 100;
        if (areBoth(distance <= 127, !isExact) && guidanceData.m_maneuver->m_route == 4 && isTurn(guidanceData.m_maneuver)
            && guidanceData.m_maneuver->m_phase > 3)
            distance = 127;
        for (int i = 0; solutionCount > i; i = (short)(i + 1)) {
            const SRouteEntry *entry = &routeEntries[i];
            if (!first && routeList()->isEnd(0)) {
                int id = lastId(routeList(), 0);
                if (entry->m_twid == (id & 0xffff7ffe) && entry->m_isForward == (id & 1)) {
                    isNotLoaded = 1;
                    continue;
                }
            }
            for (int j = first; j < last && !routeList()->isEnd(j); j++) {
                int result = checkElement(entry, i, routeList()->elementId(j), distance);
                if (result != 2) {
                    setElement(result, j, entry->m_offset);
                    return result;
                }
            }
        }
        if (isRestarted)
            break;
        first = highestElement - 5;
        if (first < 0)
            first = 0;
        last = highestElement;
        isRestarted = 1;
    }
    readCurrentSegment(startSearch.m_entries[0].m_twid);
    if (isNotLoaded) {
        rgTrace(&traceInfo, s_notLoaded);
        return 1;
    }
    return 2;
}
