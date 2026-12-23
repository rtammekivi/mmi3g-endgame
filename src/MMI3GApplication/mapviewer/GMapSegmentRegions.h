#ifndef GMAPSEGMENTREGIONS_H
#define GMAPSEGMENTREGIONS_H

struct TGMapPoint {
    unsigned m_x;
    unsigned m_y;
};

typedef unsigned long long UInt64;

enum {
    Region_All = 0xff,
    Region_RisingBelow = 0x97,
    Region_RisingAbove = 0xe9,
    Region_FallingBelow = 0x2f,
    Region_FallingAbove = 0xf4
};

static inline UInt64 multiply(unsigned a, unsigned b)
{
    return static_cast<UInt64>(a) * b;
}

static inline int computeRising(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    int regions = multiply(to.m_y - min.m_y, max.m_x - from.m_x) < multiply(min.m_y - from.m_y, to.m_x - max.m_x) ? Region_RisingBelow : 0;
    if (!regions) {
        regions = multiply(max.m_y - from.m_y, to.m_x - min.m_x) < multiply(to.m_y - max.m_y, min.m_x - from.m_x) ? Region_RisingAbove : 0;
        if (!regions)
            regions = Region_All;
    }
    return regions;
}

static inline int computeFalling(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    int regions = multiply(to.m_y - min.m_y, from.m_x - min.m_x) < multiply(min.m_y - from.m_y, min.m_x - to.m_x) ? Region_FallingBelow : 0;
    if (!regions) {
        regions = multiply(max.m_y - from.m_y, max.m_x - to.m_x) < multiply(to.m_y - max.m_y, from.m_x - max.m_x) ? Region_FallingAbove : 0;
        if (!regions)
            regions = Region_All;
    }
    return regions;
}

static inline int computeAtCorner(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to)
{
    return multiply(min.m_x - to.m_x, min.m_x - from.m_x) > multiply(from.m_y - min.m_y, to.m_x - min.m_x) ? Region_All : 0;
}

static inline int computeFallingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    int regions = multiply(from.m_y - min.m_y, to.m_x - min.m_x) < multiply(min.m_y - to.m_y, min.m_x - from.m_x) ? Region_FallingBelow : 0;
    if (!regions) {
        regions = multiply(from.m_y - max.m_y, to.m_x - max.m_x) > multiply(max.m_y - to.m_y, max.m_x - from.m_x) ? Region_FallingAbove : 0;
        if (!regions)
            regions = Region_All;
    }
    return regions;
}

static inline int computeRisingBack(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    int regions = multiply(min.m_y - to.m_y, from.m_x - max.m_x) > multiply(from.m_y - min.m_y, max.m_x - to.m_x) ? Region_RisingBelow : 0;
    if (!regions) {
        regions = multiply(from.m_y - max.m_y, min.m_x - to.m_x) > multiply(max.m_y - to.m_y, from.m_x - min.m_x) ? Region_RisingAbove : 0;
        if (!regions)
            regions = Region_All;
    }
    return regions;
}

static inline int computeAboveMinimum(const TGMapPoint &min, const TGMapPoint &from, const TGMapPoint &to)
{
    return multiply(to.m_y - min.m_y, from.m_x - min.m_x) >= multiply(min.m_y - from.m_y, min.m_x - to.m_x) ? Region_All : 0;
}

static inline int computeBelowMaximum(const TGMapPoint &from, const TGMapPoint &to, const TGMapPoint &max)
{
    return multiply(to.m_y - max.m_y, from.m_x - max.m_x) <= multiply(max.m_y - from.m_y, max.m_x - to.m_x) ? Region_All : 0;
}

#endif
