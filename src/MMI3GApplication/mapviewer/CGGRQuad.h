#ifndef CGGRQUAD_H
#define CGGRQUAD_H

#include "CGGRTransform.h"

struct TGeometryPoint {
    TGeometryPoint() : m_x(0), m_y(0) {}
    TGeometryPoint(int x, int y) : m_x(x), m_y(y) {}
    TGeometryPoint(const TGeometryPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    TGeometryPoint &operator=(const TGeometryPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int m_x;
    int m_y;
};

TGeometryPoint operator-(const TGeometryPoint &a, const TGeometryPoint &b) __asm__("FUN_08d0ba98");

struct TGeometryRect {
    TGeometryRect();
    TGeometryPoint corner(unsigned corner) const __asm__("FUN_092cfd8c");
    void include(const TGeometryPoint &point) __asm__("FUN_08d0ba20");
    int isOverlapping(TGeometryRect other) const
    {
        const TGeometryPoint &from = m_from;
        const TGeometryPoint &to = m_to;
        return other.m_from.m_x <= to.m_x && other.m_from.m_y <= to.m_y && other.m_to.m_x >= from.m_x && other.m_to.m_y >= from.m_y;
    }

    TGeometryPoint m_from;
    TGeometryPoint m_to;
};

class CGGRQuad {
public:
    CGGRQuad(const SGGRPoint *corners, const CGGRTransform &transform);
    int isVisible(const TGeometryRect &rect, unsigned char &edges) const __asm__("FUN_092d1510");
    void update() __asm__("FUN_092d1710");

private:
    enum { CornerCount = 4 };

    int isOutside(const TGeometryPoint &point, int edge) const
    {
        TGeometryPoint delta = point - m_corners[edge];
        return m_edges[edge].m_x * delta.m_y < m_edges[edge].m_y * delta.m_x;
    }

    TGeometryPoint m_corners[CornerCount];
    TGeometryPoint m_edges[CornerCount];
    int m_nearest[CornerCount];
    TGeometryRect m_bounds;
};

#endif
