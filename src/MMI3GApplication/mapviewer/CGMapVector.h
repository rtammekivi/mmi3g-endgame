#ifndef CGMAPVECTOR_H
#define CGMAPVECTOR_H

struct CGMapVector {
    CGMapVector() : m_x(0.0f), m_y(0.0f) {}
    CGMapVector(float x, float y) : m_x(x), m_y(y) {}
    CGMapVector(const CGMapVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGMapVector &operator=(const CGMapVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    float m_x;
    float m_y;
};

#endif
