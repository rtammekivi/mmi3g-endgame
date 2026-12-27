/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: */
#include "CGHydraScope.h"
#include "CGdbRawRouteContent.h"

int snapToSegment(int x1, int y1, int x2, int y2, int *x, int *y) __asm__("FUN_08ca8e58");

int CGdbRawRouteContent::findVector(int id, int x, int y, int isNear, int start) const
{
    CGHydraScope scope;
    int result = -1;
    int count = segmentCount();
    if (count <= 0)
        return result;
    if (id) {
        if ((unsigned)start < (unsigned)count && vectors()[start].m_0 == id) {
            result = start;
            return result;
        }
        if (id && (unsigned)start < (unsigned)segmentCount()) {
            for (int distance = 1; distance <= 10; distance++) {
                int next = start + distance;
                if (next < segmentCount() && vectors()[next].m_0 == id)
                    return next;
                int previous = start - distance;
                if (previous >= 0 && vectors()[previous].m_0 == id)
                    return previous;
            }
        }
        for (int i = 0; i < segmentCount(); i++) {
            if (vectors()[i].m_0 == id)
                return i;
        }
    } else {
        if (!(x | y))
            return -1;
        if (!isNear)
            return -1;
        int first = 0;
        if ((unsigned)start < (unsigned)count) {
            first = start - 20;
            first &= -(first >= 0);
            if (first > count)
                first = count;
        }
        int nearest = -1;
        int nearestDistance = -1;
        int last = first + 10;
        start = first;
        while (start < segmentCount()) {
            int nearX = x;
            int nearY = y;
            int next = start + 1;
            int distance = snapToSegment(vectors()[start].m_x, vectors()[start].m_y, vectors()[next].m_x, vectors()[next].m_y, &nearX, &nearY);
            if (distance < 2000) {
                int isFirst = nearest < 0;
                int isNearer = distance < nearestDistance;
                if (isFirst | isNearer) {
                    nearestDistance = distance;
                    nearest = start;
                }
            }
            start = next;
            if (start >= last)
                break;
        }
        return nearest;
    }
    return result;
}
