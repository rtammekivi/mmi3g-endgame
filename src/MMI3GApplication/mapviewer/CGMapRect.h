#ifndef CGMAPRECT_H
#define CGMAPRECT_H
#pragma interface

#include "CHBString.h"

struct CGMapRectPoint {
    CGMapRectPoint() : m_x(0), m_y(0) {}
    CGMapRectPoint(int x, int y) : m_x(x), m_y(y) {}
    CGMapRectPoint(const CGMapRectPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~CGMapRectPoint() {}
    CGMapRectPoint &operator=(const CGMapRectPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    CGMapRectPoint &operator-=(const CGMapRectPoint &other)
    {
        m_x -= other.m_x;
        m_y -= other.m_y;
        return *this;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }
    void setX(int x) { m_x = x; }
    void setY(int y) { m_y = y; }
    CGMapRectPoint operator+(CGMapRectPoint other) const { return CGMapRectPoint(m_x + other.m_x, m_y + other.m_y); }

    int m_x;
    int m_y;
};

class CGMapRectBase {
public:
    CGMapRectBase() __asm__("FUN_08d36008");
    virtual ~CGMapRectBase();
};

class CGMapAxisParallelRect : public CGMapRectBase {
public:
    CGMapAxisParallelRect();
    CGMapAxisParallelRect(const CGMapRectPoint &origin, const CGMapRectPoint &size);
    virtual ~CGMapAxisParallelRect() {}
    CGMapAxisParallelRect &operator=(const CGMapAxisParallelRect &other) __asm__("FUN_08d36f0c");
    CGMapAxisParallelRect &normalize() __asm__("FUN_08d37244");
    void setOrigin(int x, int y) { m_origin.setY(y); m_origin.setX(x); }
    void setSize(const CGMapRectPoint &size) { m_size = size; }
    CGMapAxisParallelRect square(int size, const CGMapRectPoint &center) const __asm__("FUN_08d37318");
    int contains(const CGMapRectPoint &point) const __asm__("FUN_08d37ad4");
    int intersects(const CGMapAxisParallelRect &other) const __asm__("FUN_08d3c54c");
    CGMapRectPoint corner(unsigned index) const __asm__("FUN_08d3c5f8");
    CGMapRectPoint center() const __asm__("FUN_08d3c5b8");
    CGMapRectPoint middle() const { return CGMapRectPoint(m_origin.x() + m_size.x() / 2, m_origin.y() + m_size.y() / 2); }
    void appendTo(CHBString &text) const __asm__("FUN_08d3c674");
    CGMapRectPoint end() const { return m_origin + m_size; }


private:
    CGMapRectPoint m_origin;
    CGMapRectPoint m_size;
};

class CGMapRotatedRect : public CGMapRectBase {
public:
    CGMapRotatedRect();
    CGMapRotatedRect(const CGMapAxisParallelRect &rect);
    virtual ~CGMapRotatedRect();
    CGMapRotatedRect &operator=(const CGMapRotatedRect &other) __asm__("FUN_08d36f2c");
    int contains(const CGMapRectPoint &point) const __asm__("FUN_08d3c3a0");
    CGMapRectPoint corner(int index) const __asm__("FUN_08d3c46e");
    CGMapRectPoint center() const __asm__("FUN_08d3c434");
    void appendTo(CHBString &text) const __asm__("FUN_08d3c48c");
    void updateBounds() __asm__("FUN_08d38090");
    void clear()
    {
        for (unsigned i = 0; i < 4; i++)
            m_corners[i] = CGMapRectPoint();
    }

private:
    CGMapRectPoint m_corners[4];
    CGMapAxisParallelRect m_inner;
    CGMapAxisParallelRect m_outer;
};

#endif
