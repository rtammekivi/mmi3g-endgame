/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "rgTrace.h"

struct SStartVector {
    int m_twid;
    char m_direction;
    int m_8[7];
};

struct SStartSearch {
    int m_0[5];
    SStartVector m_vectors[8];
};

extern SStartSearch startSearch __asm__("d_09caff08");
extern int positionMode __asm__("d_09cafd3c");
extern int currentElement __asm__("d_09cafe60");
extern short solutionCount __asm__("d_09cafed4");
extern int startTwid __asm__("d_09cafe68");
extern char startDirection __asm__("d_09cafe64");
extern const char s_secondBest[] __asm__("s_0945dd98");
extern const char s_best[] __asm__("s_0945ddc0");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int optimizerState() __asm__("FUN_0829d5f4");
int routeTwid(CRGRouteList *list, int element) __asm__("FUN_08298b58");
void readCurrentSegment(int id) __asm__("FUN_0829c7cc");
int selectStartVector() __asm__("FUN_0829cd70");

int selectStartVector()
{
    if (positionMode != 4)
        return 5;
    startTwid = startSearch.m_vectors[0].m_twid;
    startDirection = startSearch.m_vectors[0].m_direction;
    if (solutionCount > 1 && optimizerState()) {
        int twid = routeTwid(routeList(), currentElement);
        if (startSearch.m_vectors[0].m_direction == 1 ? (startSearch.m_vectors[0].m_twid | 1) == twid
                                                      : startSearch.m_vectors[0].m_twid == twid) {
            startTwid = startSearch.m_vectors[1].m_twid;
            startDirection = startSearch.m_vectors[1].m_direction;
            rgTrace(&traceInfo, s_secondBest, startTwid, startDirection);
            goto read;
        }
    }
    rgTrace(&traceInfo, s_best, startTwid, startDirection);
read:
    readCurrentSegment(startTwid);
    return 0;
}
