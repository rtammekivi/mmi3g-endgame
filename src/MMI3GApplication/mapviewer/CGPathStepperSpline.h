#ifndef CGPATHSTEPPERSPLINE_H
#define CGPATHSTEPPERSPLINE_H

#pragma interface

#include "CGMapJVRenderer.h"

class CGFixed {
public:
    CGFixed() : m_value(0) {}
    explicit CGFixed(int value) : m_value(value << 16) {}
    CGFixed(const CGFixed &other) : m_value(other.m_value) {}
    CGFixed &operator=(const CGFixed &other)
    {
        m_value = other.m_value;
        return *this;
    }
    CGFixed &operator+=(const CGFixed &other) { return *this = *this + other; }
    CGFixed operator+(const CGFixed &other) const __asm__("FUN_09244f4c");
    CGFixed operator/(const CGFixed &other) const __asm__("FUN_09245038");
    CGFixed operator*(const CGFixed &other) const __asm__("FUN_09245064");
    CGFixed operator-() const __asm__("FUN_09245090");

private:
    int m_value;
};

class CGPathStepper {
public:
    CGPathStepper();
    virtual ~CGPathStepper();
    virtual int setPath(const CScreenPoint *points, int count, int width, int, int, int isForward) __asm__("FUN_08d03dac");

protected:
    int m_count;
    int m_8;
    int m_12;
    int m_16;
    const CScreenPoint *m_points;
    int m_isForward;

    const CScreenPoint &point(int index) const
    {
        static const CScreenPoint none(0, 0);
        if (m_points && index < m_count)
            return m_isForward ? m_points[index] : m_points[m_count - index - 1];
        return none;
    }
};

class CGPathStepperSpline : public CGPathStepper {
public:
    enum { MaxPointAmount = 60, WeightAmount = 257, CoordinateLimit = 5000, MaxDistance = 1000 };

    CGPathStepperSpline();
    virtual ~CGPathStepperSpline();
    void getPosition(int offset, int index, CGFixed &x, CGFixed &y) const __asm__("FUN_08cffc54");
    void setCurve(const CScreenPoint *points, int count, int width, int, int, int isForward) __asm__("FUN_08cffae0");

private:
    struct Segment {
        int m_0[5];
    };

    CScreenPoint m_curve[MaxPointAmount];
    const CGFixed (*m_weights)[WeightAmount];
    CGFixed m_endX;
    CGFixed m_endY;
    CGFixed m_startX;
    CGFixed m_startY;
    unsigned short m_528;
    unsigned short m_530;
    Segment m_segments[61];
    int m_1752[14];
    int m_minDistance;
};

#endif
