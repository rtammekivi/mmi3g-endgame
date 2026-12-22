/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 __divdi3_i4=0x0804ab70 __sdivsi3_i4=0x08048e3c */

#include "xacTypes.h"

typedef struct {
    int m_x;
    int m_y;
    int m_firstX;
    int m_firstY;
    short m_count;
} SXacSums;

int abs(int value);
extern const unsigned short g_scales[] __asm__("d_09435878");
SXacPoint *xacSetScale(SXacPoint *point) __asm__("FUN_0827c314");
int xacScaledDistance(int first, unsigned firstScale, int second, unsigned secondScale) __asm__("FUN_0827c60c");
void xacGetDirection(const SXacPoint *from, const SXacPoint *to, int *distance, short *angle) __asm__("FUN_0827c708");
void xacAddToSums(SXacSums *sums, const SXacPoint *point) __asm__("FUN_0827ccc4");
int xacGetAverage(const SXacSums *sums, SXacPoint *point) __asm__("FUN_0827cd34");
int xacIsPointEmpty(const SXacPoint *point) __asm__("FUN_0827c2f0");
void xacClearPoint(SXacPoint *point) __asm__("FUN_0827c2cc");
int xacDistance(int x, int y) __asm__("FUN_08e80968");
void xacPolar(int x, int y, int *distance, int *angle) __asm__("FUN_08e80b14");
void xacMoveToMiddle(SXacPoint *point, const SXacPoint *other) __asm__("FUN_0827c3d8");
int xacIsInside(const SXacPos *position, const SXacPos *low, const SXacPos *high) __asm__("FUN_0827c418");
void xacInterpolate(SXacPoint *from, SXacPoint *to, int part, int whole, SXacPoint *result) __asm__("FUN_0827c7ac");
void xacInterpolatePoint(SXacPoint *from, SXacPoint *to, int part, int whole,
                         SXacPoint *result) __asm__("FUN_0827c844");
void xacClearSums(SXacSums *sums) __asm__("FUN_0827cca0");

int xacDistanceX(const SXacPoint *from, const SXacPoint *to) __asm__("FUN_0827c670");
int xacPointDistance(const SXacPoint *from, const SXacPoint *to) __asm__("FUN_0827c6ac");
int xacNearestOnLine(SXacPoint *from, SXacPoint *to, const SXacPoint *point, SXacPoint *result) __asm__("FUN_0827ca2c");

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
        sums->m_x = 0;
        sums->m_y = 0;
        sums->m_firstX = 0;
        sums->m_firstY = 0;
    }
}

SXacPoint *xacSetScale(SXacPoint *point)
{
    if (!point)
        return 0;
    int y = point->m_y;
    y = abs(y);
    unsigned index = y >> 15;
    int scale = 45;
    if (index <= 304) {
        int part = y & 0x7fff;
        scale = (unsigned short)(((0x8000 - part) * g_scales[index] + part * g_scales[index + 1] + 0x3fff) >> 15);
    }
    point->m_value = scale;
    return point;
}

int xacScaledDistance(int first, unsigned firstScale, int second, unsigned secondScale)
{
    int distance = first - second;
    int signedResult = 0;
    if (distance) {
        unsigned size = abs(distance);
        unsigned scale = firstScale + secondScale;
        unsigned result;
        if ((short)size == size)
            result = (size * scale + (scale >> 1)) >> 16;
        else
            result = ((unsigned long long)size * scale + (scale >> 1)) >> 16;
        if (!result)
            result = 1;
        signedResult = -result;
        if (distance >= 0)
            signedResult = result;
    }
    return signedResult;
}

void xacGetDirection(const SXacPoint *from, const SXacPoint *to, int *distance, short *angle)
{
    if (from)
        if (to) {
            int x = xacScaledDistance(from->m_x, from->m_value, to->m_x, to->m_value);
            int y = from->m_y - to->m_y;
            if (angle) {
                int direction;
                xacPolar(x, y, distance, &direction);
                direction = (direction + 127) / 256;
                if (direction > 359)
                    direction -= 360;
                *angle = direction;
            } else if (distance) {
                *distance = xacDistance(x, y);
            }
        }
}

void xacInterpolate(SXacPoint *from, SXacPoint *to, int part, int whole, SXacPoint *result)
{
    if (part <= 0) {
        *result = *from;
    } else {
        result->m_x = to->m_x + (long long)(from->m_x - to->m_x) * whole / part;
        result->m_y = to->m_y + (long long)(from->m_y - to->m_y) * whole / part;
        result->m_flags = to->m_flags;
        result->m_type = to->m_type;
        result->m_value = to->m_value;
    }
}

void xacAddToSums(SXacSums *sums, const SXacPoint *point)
{
    if (sums)
        if (point)
            if (!xacIsPointEmpty(point)) {
                if (!sums->m_count) {
                    sums->m_x = 0;
                    sums->m_y = 0;
                    sums->m_firstX = point->m_x;
                    sums->m_firstY = point->m_y;
                } else {
                    sums->m_x += point->m_x - sums->m_firstX;
                    sums->m_y += point->m_y - sums->m_firstY;
                }
                if (sums->m_count != 0x7fff)
                    sums->m_count++;
            }
}

int xacGetAverage(const SXacSums *sums, SXacPoint *point)
{
    if (!sums)
        return 0;
    if (!point)
        return 0;
    int count = sums->m_count;
    xacClearPoint(point);
    if (!count)
        return 0;
    point->m_x = sums->m_firstX + sums->m_x / count;
    point->m_y = sums->m_firstY + sums->m_y / count;
    if (!xacSetScale(point))
        return 0;
    return count;
}

static inline long long xacMultiply(long long a, long long b)
{
    return a * b;
}

int xacNearestOnLine(SXacPoint *from, SXacPoint *to, const SXacPoint *point, SXacPoint *result)
{
    SXacPoint nearest;
    int x;
    int y;
    int length;
    long long product;
    long long square;
    int part;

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
            *result = *from;
        return xacPointDistance(from, point);
    }
    product = xacMultiply(xacDistanceX(from, point), x) + xacMultiply(from->m_y - point->m_y, y);
    if (product <= 0) {
        if (result)
            *result = *from;
        return xacPointDistance(from, point);
    }
    square = xacMultiply(x, x) + xacMultiply(y, y);
    if (product >= square) {
        if (result)
            *result = *to;
        return xacPointDistance(to, point);
    }
    part = (product + length / 2) / length;
    xacInterpolate(to, from, length, part, &nearest);
    if (result)
        *result = nearest;
    return xacPointDistance(&nearest, point);
}
