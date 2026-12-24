#ifndef CGPOLYGONCLIPPER_H
#define CGPOLYGONCLIPPER_H

#include "CGGRTransform.h"

struct SGPolygonVector {
    SGPolygonVector() {}
    SGPolygonVector(float x, float y) : m_x(x), m_y(y) {}
    SGPolygonVector(const SGPolygonVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    SGPolygonVector &operator=(const SGPolygonVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    float m_x;
    float m_y;
};

struct SGPolygonVertex : SGPolygonVector {
    SGPolygonVertex(const SGGRPosition &position);
    SGPolygonVertex(const SGPolygonVector &position);
    SGPolygonVertex(const SGPolygonVertex *a, const SGPolygonVertex *b, float ratio);
    SGPolygonVertex &operator=(const SGPolygonVertex &other)
    {
        SGPolygonVector::operator=(other);
        m_next = other.m_next;
        return *this;
    }
    int operator==(const SGPolygonVertex &other) const __asm__("FUN_093c56b4");
    int operator<(const SGPolygonVertex &other) const __asm__("FUN_093c5724");
    int count() const
    {
        const SGPolygonVertex *vertex = this;
        int count = 0;
        do {
            vertex = vertex->m_next;
            count++;
        } while (vertex != this);
        return count;
    }

    SGPolygonVertex *m_next;
};

SGPolygonVertex *copyPolygon(const SGPolygonVertex *polygon) __asm__("FUN_093c5770");
void deletePolygon(SGPolygonVertex *polygon) __asm__("FUN_093c566c");
SGPolygonVector operator*(const SGPolygonVector &vector, float factor) __asm__("FUN_08d0f2c0");
SGPolygonVector operator+(const SGPolygonVector &a, const SGPolygonVector &b) __asm__("FUN_08d0f2f0");
SGPolygonVector operator-(const SGPolygonVertex &a, const SGPolygonVertex &b) __asm__("FUN_09275ddc");
float triangleArea(const SGPolygonVector &a, const SGPolygonVector &b) __asm__("FUN_0931ba30");

struct CGHorizontalAxis {
    static float value(const SGPolygonVertex &vertex) { return vertex.m_x; }
};

struct CGVerticalAxis {
    static float value(const SGPolygonVertex &vertex) { return vertex.m_y; }
};

template <class Axis> class CGPolygonClipper {
public:
    CGPolygonClipper(int isBelow, float limit);
    ~CGPolygonClipper() {}
    void classify(SGPolygonVertex *polygon, int &isInside, int &isOutside, SGPolygonVertex *&lastInside, SGPolygonVertex *&firstOutside, SGPolygonVertex *&lastOutside, SGPolygonVertex *&firstInside) const;
    SGPolygonVertex *intersect(const SGPolygonVertex *a, const SGPolygonVertex *b) const;
    SGPolygonVertex *cut(const SGPolygonVertex *a, const SGPolygonVertex *b) const;
    SGPolygonVertex *simplify(SGPolygonVertex *polygon) const;
    SGPolygonVertex *clip(SGPolygonVertex *polygon, int &isInside, int &isOutside) const;

private:
    int contains(const SGPolygonVertex &vertex) const { return m_isBelow == (m_limit > Axis::value(vertex)); }

    float m_limit;
    int m_isBelow;
};

#endif
