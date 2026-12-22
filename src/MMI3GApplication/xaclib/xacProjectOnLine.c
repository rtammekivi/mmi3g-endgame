/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __divdi3_i4=0x0804ab70 */

#include "xacTypes.h"

int xacScaledDistance(int first, unsigned firstScale, int second, unsigned secondScale) __asm__("FUN_0827c60c");
void xacClearPoint(SXacPoint *point) __asm__("FUN_0827c2cc");
int xacDistance(int x, int y) __asm__("FUN_08e80968");
void xacInterpolate(SXacPoint *from, SXacPoint *to, int part, int whole, SXacPoint *result) __asm__("FUN_0827c7ac");

int xacProjectOnLine(SXacPoint *from, SXacPoint *to, const SXacPoint *point, SXacPoint *result,
                     int *distance) __asm__("FUN_0827c870");

static inline long long xacMultiply(long long first, long long second)
{
    return first * second;
}

int xacProjectOnLine(SXacPoint *from, SXacPoint *to, const SXacPoint *point, SXacPoint *result, int *distance)
{
    SXacPoint nearest;
    int x;
    int y;
    int length;
    int part;
    long long product;

    if (!from)
        return 0;
    if (!to)
        return 0;
    if (!point)
        return 0;
    x = xacScaledDistance(from->m_x, from->m_value, to->m_x, to->m_value);
    y = from->m_y - to->m_y;
    length = xacDistance(x, y);
    if (length <= 0) {
        if (result)
            xacClearPoint(result);
        if (distance)
            *distance = 0;
        return 0;
    }
    product = xacMultiply(xacScaledDistance(from->m_x, from->m_value, point->m_x, point->m_value), x) +
              xacMultiply(from->m_y - point->m_y, y);
    part = (product + length / 2) / length;
    if (!result && distance)
        result = &nearest;
    if (result)
        xacInterpolate(to, from, length, part, result);
    if (result && distance)
        *distance = xacDistance(xacScaledDistance(result->m_x, result->m_value, point->m_x, point->m_value),
                                result->m_y - point->m_y);
    return part;
}
