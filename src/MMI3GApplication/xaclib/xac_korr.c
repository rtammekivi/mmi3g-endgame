/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacTypes.h"

typedef struct {
    int m_sums[4];
    short m_count;
} SXacSums;

void xacMoveToMiddle(SXacPoint *point, const SXacPoint *other) __asm__("FUN_0827c3d8");
int xacIsInside(const SXacPos *position, const SXacPos *low, const SXacPos *high) __asm__("FUN_0827c418");
void xacInterpolate(SXacPoint *from, SXacPoint *to, int part, int whole, SXacPoint *result) __asm__("FUN_0827c7ac");
void xacInterpolatePoint(SXacPoint *from, SXacPoint *to, int part, int whole, SXacPoint *result)
    __asm__("FUN_0827c844");
void xacClearSums(SXacSums *sums) __asm__("FUN_0827cca0");

void xacMoveToMiddle(SXacPoint *point, const SXacPoint *other)
{
    if (point)
        if (other) {
            point->m_x = (point->m_x + other->m_x) >> 1;
            point->m_y = (point->m_y + other->m_y) >> 1;
            point->m_value = (point->m_value >> 1) + (other->m_value >> 1);
        }
}

int xacIsInside(const SXacPos *position, const SXacPos *low, const SXacPos *high)
{
    if (!position)
        return 0;
    if (!low)
        return 0;
    if (!high)
        return 0;
    if (position->m_x > high->m_x)
        return 0;
    if (position->m_y > high->m_y)
        return 0;
    if (position->m_x < low->m_x)
        return 0;
    return position->m_y >= low->m_y;
}

void xacInterpolatePoint(SXacPoint *from, SXacPoint *to, int part, int whole, SXacPoint *result)
{
    if (from)
        if (to)
            if (result)
                xacInterpolate(from, to, part, whole, result);
}

void xacClearSums(SXacSums *sums)
{
    if (sums) {
        sums->m_count = 0;
        sums->m_sums[0] = 0;
        sums->m_sums[1] = 0;
        sums->m_sums[2] = 0;
        sums->m_sums[3] = 0;
    }
}
