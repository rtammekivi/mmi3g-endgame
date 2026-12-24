#ifndef CGCITYFRUSTUM_H
#define CGCITYFRUSTUM_H

#include "CGSceneryGeometry.h"

struct CGCityPlane {
    float distance(const CGSceneryPoint &point) const
    {
        return m_offset + (m_normal.m_x * point.m_x + m_normal.m_y * point.m_y + m_normal.m_z * point.m_z);
    }

    CGSceneryPoint m_normal;
    int m_12[5];
    float m_offset;
};

class CGCityFrustum {
public:
    int intersects(const CGSceneryPoint &centre, unsigned short &planes, float radius) const
        __asm__("FUN_093632cc");
    int intersects(const CGSceneryPoint &centre, float radius) const __asm__("FUN_09363354");

private:
    CGCityPlane m_planes[6];
};

#endif
