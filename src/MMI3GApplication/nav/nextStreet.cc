/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"

struct SStartSearch {
    int m_0[5];
    int m_twid;
};

extern SStartSearch startSearch __asm__("d_09caff08");
extern int positionMode __asm__("d_09cafd3c");
extern int highestElement __asm__("d_09cafe5c");
extern int currentElement __asm__("d_09cafe60");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int currentStreet() __asm__("FUN_082b411c");
void setElement(int isExact, int index, int offset) __asm__("FUN_0829ca38");
void readCurrentSegment(int id) __asm__("FUN_0829c7cc");
int findCurrentStreet() __asm__("FUN_0829cab4");

int findCurrentStreet()
{
    if (positionMode != 3 && positionMode != 4)
        return 5;
    int street = currentStreet() & 0xffff7ffe;
    for (int pass = 0; pass <= 1; pass++) {
        int first;
        int last;
        if (pass == 0) {
            first = highestElement;
            last = first + 50;
        } else {
            first = highestElement - 5;
            if (first < 0)
                first = 0;
            last = highestElement;
        }
        for (int i = first; i < last; i++) {
            if (routeList()->isEnd(i))
                break;
            if (routeList()->streetId(i) == street) {
                setElement(1, i, routeList()->length(currentElement) - 1);
                return 1;
            }
        }
    }
    readCurrentSegment(startSearch.m_twid);
    return 2;
}
