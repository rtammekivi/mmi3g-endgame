#ifndef CGCITYFRUSTUM_H
#define CGCITYFRUSTUM_H

#include "CGSceneryGeometry.h"
#include "CGCityVisibleSpots.h"

struct CGCityPlane {
    float distance(const CGSceneryPoint &point) const
    {
        return m_offset + (m_normal.m_x * point.m_x + m_normal.m_y * point.m_y + m_normal.m_z * point.m_z);
    }

    float distance(const CGCityVector &point) const
    {
        return m_offset + (m_normal.m_x * point.m_values[0] + m_normal.m_y * point.m_values[1] +
                           m_normal.m_z * point.m_values[2]);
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

    int intersects(const CGCityVector &centre, float radius, unsigned short &planes) const
        __asm__("FUN_093632cc");
    int intersects(const CGCityVector &centre, float radius) const __asm__("FUN_09363354");
    const CGCityPlane &nearPlane() const { return m_planes[4]; }
    const CGCityPlane &farPlane() const { return m_planes[5]; }
    float depth() const
    {
        float distance = farPlane().distance(eye());
        distance += nearPlane().distance(eye());
        return distance;
    }
    CGCityVector eye() const { return m_eye; }

private:
    CGCityPlane m_planes[6];
    int m_216[6];
    CGCityVector m_eye;
};

#endif
