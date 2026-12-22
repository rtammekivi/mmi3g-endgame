#ifndef CGPATHSTEPPERSPLINE_H
#define CGPATHSTEPPERSPLINE_H

#include "CGPathStepperLinear.h"

#pragma interface

class CGFixedValue {
public:
    CGFixedValue() : m_value(0) {}
    CGFixedValue(int value) : m_value(value << 16) {}
    CGFixedValue(float value) : m_value((int)(value * 65536.0)) {}
    CGFixedValue(const CGFixedValue &other) : m_value(other.m_value) {}
    CGFixedValue &operator=(const CGFixedValue &other)
    {
        m_value = other.m_value;
        return *this;
    }
    CGFixedValue operator+(const CGFixedValue &other) const __asm__("FUN_09244f4c");
    CGFixedValue operator-(const CGFixedValue &other) const __asm__("FUN_092450d8");
    CGFixedValue operator/(const CGFixedValue &other) const __asm__("FUN_09245038");
    CGFixedValue operator*(const CGFixedValue &other) const __asm__("FUN_09245064");
    CGFixedValue &operator+=(const CGFixedValue &other)
    {
        *this = *this + other;
        return *this;
    }
    int operator>(const CGFixedValue &other) const { return m_value > other.m_value; }
    int operator>=(const CGFixedValue &other) const { return m_value >= other.m_value; }
    int operator<(const CGFixedValue &other) const { return m_value < other.m_value; }
    int operator==(const CGFixedValue &other) const { return m_value == other.m_value; }
    int operator!=(const CGFixedValue &other) const { return m_value != other.m_value; }
    int sign() const { return m_value < 0 ? -1 : 1; }
    int fraction() const { return m_value >> 8; }
    int direction() const { return m_value >> 12; }
    int rounded() const __asm__("FUN_09245114");

private:
    int m_value;
};

struct CGSplineSection {
    int m_length;
    int m_deltaX;
    int m_deltaY;
    int m_angle;
    CGFixedValue m_factor;
};

struct CGPathLabel {
    int m_0[7];
    unsigned short m_width;
    unsigned short m_height;
};

struct CGSplinePosition {
    int x() const { return m_point[0].rounded(); }
    int y() const { return m_point[1].rounded(); }
    void setPoint(const CGPathPoint &point)
    {
        m_point[0] = CGFixedValue(point.m_x);
        m_point[1] = CGFixedValue(point.m_y);
    }

    CGFixedValue m_offset;
    CGFixedValue m_point[2];
    int m_index;
    int m_angle;
    int m_turn;
};

class CGPathStepperSpline : public CGPathStepperBase {
public:
    CGPathStepperSpline();
    virtual ~CGPathStepperSpline();
    virtual int start(const CGPathPoint *points, int count, int tolerance, int *context,
                      CGPathAngleCorrection *correction, int isForward);
    virtual CGFloatValue step(const CGFloatValue &length);
    virtual void moveSideways(int distance, int *result);
    virtual int move(int *result);
    virtual unsigned short angle() const;
    virtual int pixelX() const;
    virtual int pixelY() const;
    virtual int x() const;
    virtual int y() const;
    virtual void save();
    virtual void restore();
    virtual int length() const;
    virtual void visit(void (*visitor)(int x, int y, void *context), void *context);

private:
    enum { MaximumPoints = 60, SectionResolution = 256 };

    void evaluate(int offset, int index, CGFixedValue *x, CGFixedValue *y) __asm__("FUN_08cffc54");
    void setControlPoints(const CGPathPoint *points, int count, int tolerance, int *context,
                          CGPathAngleCorrection *correction, int isForward) __asm__("FUN_08cffae0");
    void advance(CGFixedValue remaining);
    CGFixedValue scaled(int index, int distance) const;
    int moveLabel(const CGPathLabel &label, int distance, CGPathPoint *point, unsigned short *angle);
    void update()
    {
        evaluate(m_position.m_offset.rounded(), m_position.m_index, &m_position.m_point[0],
                 &m_position.m_point[1]);
    }

    CGPathPoint m_controlPoints[MaximumPoints];
    int m_firstIndex;
    CGFixedValue m_endSlopeX;
    CGFixedValue m_endSlopeY;
    CGFixedValue m_startSlopeX;
    CGFixedValue m_startSlopeY;
    unsigned short m_startAngle;
    unsigned short m_endAngle;
    CGSplineSection m_sections[MaximumPoints + 1];
    CGSplinePosition m_position;
    CGSplinePosition m_savedPosition;
    int m_length;
};

#endif
