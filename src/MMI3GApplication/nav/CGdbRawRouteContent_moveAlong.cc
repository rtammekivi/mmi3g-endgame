/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin */
/* asmtree-syms: abs=0x0804cdac __movstrSI12_i4=0x0804d180 _ZN15CScaledPositionC1Ev=0x08ca7e94 */
#include "CGHydraScope.h"
#include "CGdbRawRouteContent.h"

struct SProjectedPosition {
    int m_x;
    int m_y;
    char m_kind;
    char m_level;
    unsigned short m_xScale;
};

class CScaledPosition : public SProjectedPosition {
public:
    CScaledPosition();
    void set(const SRouteVector &vector)
    {
        m_x = vector.m_x;
        m_y = vector.m_y;
    }
};

extern "C" int abs(int value);
int snapToSegment(int x1, int y1, int x2, int y2, int *x, int *y) __asm__("FUN_08ca8e58");
int positionDistance(const CScaledPosition *from, const CScaledPosition *to) __asm__("FUN_08ca8144");
void projectValidPosition(const CScaledPosition *from, const CScaledPosition *to, int length, int offset, SProjectedPosition *result) __asm__("FUN_08ca82d4");
CScaledPosition *updateScale(CScaledPosition *position) __asm__("FUN_08ca82f0");
int positionOnLine(int x, int y, int fromX, int fromY, int toX, int toY) __asm__("FUN_08ca9044");

inline int isSame(int first, int second)
{
    return first == second;
}

inline int isOutside(int index, int last)
{
    return index < 0 | index > last;
}

int CGdbRawRouteContent::moveAlong(unsigned id, int isExact, int first, int x, int y, int distance, int isOnRoute, int *const movedIndex, int *const movedX, int *const movedY)
{
    CGHydraScope scope;
    int index = first;
    int last = m_vectorCount - 1;
    if (id) {
        for (; index < last; index++) {
            unsigned vectorId = vector(index).m_0;
            if (isExact) {
                if (vectorId == id)
                    break;
            } else if ((vectorId & ~1) == (id & ~1)) {
                break;
            }
        }
    }
    if (isOutside(index, last) || (index == last && (distance >= 0 || isSame(isOnRoute, 0))))
        return 0;
    if (!(x | y) || (isOnRoute && isSame(index, last))) {
        const SRouteVector &point = vector(index);
        x = point.m_x;
        y = point.m_y;
    } else if (isOnRoute) {
        const SRouteVector &from = vector(index);
        const SRouteVector &to = vector(index + 1);
        snapToSegment(from.m_x, from.m_y, to.m_x, to.m_y, &x, &y);
    }
    *movedIndex = index;
    *movedX = x;
    *movedY = y;
    CScaledPosition start;
    start.m_x = x;
    start.m_y = y;
    updateScale(&start);
    int remaining = abs(distance);
    if (isOnRoute) {
        CScaledPosition previous = start;
        int end = last + (distance < 0);
        while (*movedIndex < end && *movedIndex >= 0) {
            CScaledPosition next;
            if (distance > 0)
                next.set(vector(*movedIndex + 1));
            else
                next.set(vector(*movedIndex));
            updateScale(&next);
            int length = positionDistance(&previous, &next);
            if (length >= remaining) {
                SProjectedPosition result;
                int total = positionDistance(&previous, &next);
                projectValidPosition(&next, &previous, total, remaining, &result);
                *movedX = result.m_x;
                *movedY = result.m_y;
                if (distance >= 0) {
                    if (*movedIndex + 1 == end && (m_backwardEnd.m_x || m_backwardEnd.m_y)) {
                        if (positionOnLine(*movedX, *movedY, previous.m_x, previous.m_y, m_backwardEnd.m_x, m_backwardEnd.m_y) > 0)
                            return 0;
                    }
                } else if (*movedIndex == 0 && (m_end.m_x || m_end.m_y)) {
                    if (positionOnLine(*movedX, *movedY, previous.m_x, previous.m_y, m_end.m_x, m_end.m_y) > 0)
                        return 0;
                }
                return 1;
            }
            previous = next;
            remaining -= length;
            if (distance > 0)
                ++*movedIndex;
            else
                --*movedIndex;
        }
        return 0;
    } else {
        CScaledPosition previous;
        if (distance > 0)
            previous.set(vector(*movedIndex));
        else
            previous.set(vector(*movedIndex + 1));
        updateScale(&previous);
        int length = positionDistance(&start, &previous);
        while (*movedIndex < last && *movedIndex >= 0) {
            CScaledPosition next;
            if (distance > 0)
                next.set(vector(*movedIndex + 1));
            else
                next.set(vector(*movedIndex));
            updateScale(&next);
            int nextLength = positionDistance(&start, &next);
            if (nextLength >= remaining) {
                if (nextLength == length) {
                    if (*movedIndex == index) {
                        *movedX = next.m_x;
                        *movedY = next.m_y;
                    } else {
                        *movedX = previous.m_x;
                        *movedY = previous.m_y;
                    }
                } else {
                    SProjectedPosition result;
                    int total = positionDistance(&previous, &next);
                    int offset = abs(length - remaining);
                    projectValidPosition(&next, &previous, total, offset, &result);
                    *movedX = result.m_x;
                    *movedY = result.m_y;
                }
                return 1;
            }
            previous = next;
            length = nextLength;
            if (distance > 0)
                ++*movedIndex;
            else
                --*movedIndex;
        }
        return 0;
    }
}
