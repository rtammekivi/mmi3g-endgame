#ifndef CGPATHSTEPPERLINEAR_H
#define CGPATHSTEPPERLINEAR_H

#pragma interface

class CGFloatValue {
public:
    CGFloatValue() : m_value(0.0f) {}
    CGFloatValue(float value) : m_value(value) {}
    CGFloatValue(int value) : m_value(value) {}
    CGFloatValue(const CGFloatValue &other) : m_value(other.m_value) {}
    ~CGFloatValue() {}
    CGFloatValue &operator=(const CGFloatValue &other)
    {
        m_value = other.m_value;
        return *this;
    }
    CGFloatValue operator+(const CGFloatValue &other) const { return CGFloatValue(m_value + other.m_value); }
    CGFloatValue operator-(const CGFloatValue &other) const { return CGFloatValue(m_value - other.m_value); }
    CGFloatValue operator*(const CGFloatValue &other) const { return CGFloatValue(m_value * other.m_value); }
    CGFloatValue operator/(const CGFloatValue &other) const { return CGFloatValue(m_value / other.m_value); }
    CGFloatValue &operator+=(const CGFloatValue &other)
    {
        m_value += other.m_value;
        return *this;
    }
    CGFloatValue &operator-=(const CGFloatValue &other)
    {
        m_value -= other.m_value;
        return *this;
    }
    CGFloatValue &operator/=(const CGFloatValue &other)
    {
        m_value /= other.m_value;
        return *this;
    }
    CGFloatValue operator-() const { return CGFloatValue(-m_value); }
    int operator!=(const CGFloatValue &other) const { return m_value != other.m_value; }
    int operator>(const CGFloatValue &other) const { return m_value > other.m_value; }
    int operator<(const CGFloatValue &other) const { return m_value < other.m_value; }
    float value() const { return m_value; }
    int truncated() const { return (int)m_value; }
    int rounded() const { return m_value < 0 ? (int)(m_value - 0.5) : (int)(m_value + 0.5); }

private:
    float m_value;
};

struct CGFloatPoint {
    CGFloatValue m_x;
    CGFloatValue m_y;
};

struct CGPathPoint {
    CGPathPoint() : m_x(0), m_y(0) {}
    CGPathPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGPathPoint() {}
    CGPathPoint &operator=(const CGPathPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int x() const { return m_x; }
    int y() const { return m_y; }
    int operator!=(const CGPathPoint &other) const { return m_x != other.m_x || m_y != other.m_y; }

    int m_x;
    int m_y;
};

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
    CGFixedValue operator-() const __asm__("FUN_09245090");
    CGFixedValue operator/(const CGFixedValue &other) const __asm__("FUN_09245038");
    CGFixedValue operator*(const CGFixedValue &other) const __asm__("FUN_09245064");
    CGFixedValue &operator+=(const CGFixedValue &other)
    {
        *this = *this + other;
        return *this;
    }
    int raw() const { return m_value; }
    int operator>(const CGFixedValue &other) const { return m_value > other.m_value; }
    int operator>=(const CGFixedValue &other) const { return m_value >= other.m_value; }
    int operator<(const CGFixedValue &other) const { return m_value < other.m_value; }
    int operator==(const CGFixedValue &other) const { return m_value == other.m_value; }
    int operator!=(const CGFixedValue &other) const { return m_value != other.m_value; }
    static CGFixedValue raw(int value)
    {
        CGFixedValue result;
        result.m_value = value;
        return result;
    }
    int sign() const { return m_value < 0 ? -1 : 1; }
    int fraction() const { return m_value >> 8; }
    float toFloat() const { return m_value / 65536.0; }
    int direction() const { return m_value >> 12; }
    int rounded() const __asm__("FUN_09245114");

private:
    int m_value;
};

struct CGPathBuffer {
    CGPathPoint *reserve(unsigned count)
    {
        if (count > m_capacity) {
            delete[] m_points;
            m_points = new CGPathPoint[count];
            m_capacity = m_points ? count : 0;
        }
        return m_points;
    }

    CGPathPoint *m_points;
    unsigned m_capacity;
};

class CGPathAngleCorrection {
public:
    virtual unsigned short correct(unsigned short angle);
};

struct CGPathPosition {
    int m_steps;
    int m_index;
    CGFloatPoint m_point;
    unsigned short m_angle;
    unsigned short m_correctedAngle;
    unsigned char m_direction;
    int m_deltaX;
    int m_deltaY;
    int m_turn;
    unsigned short m_lastAngle;
    int m_isFirst;
};

struct CGPathBox {
    int m_0[7];
    short m_width;
    short m_height;
    int m_32[3];
    int m_angle;
    int m_48[2];
    int m_isRotated;
};

struct SGPathSection;

class CGPathStepperBase {
public:
    CGPathStepperBase();
    virtual ~CGPathStepperBase();
    virtual int start(const CGPathPoint *points, int count, CGPathBuffer &buffer, const CGFixedValue &offset,
                      CGPathAngleCorrection *correction, int isForward) = 0;
    virtual int moveLabel(const CGPathBox &label, int distance, CGPathPoint *point, unsigned short *angle, unsigned char flags) = 0;
    virtual void moveSideways(int distance, int isAngleKept) = 0;
    virtual int move(int isAngleKept) = 0;
    virtual unsigned short angle() const = 0;
    virtual int pixelX() const = 0;
    virtual int pixelY() const = 0;
    virtual int x() const = 0;
    virtual int y() const = 0;
    virtual void save() = 0;
    virtual void restore() = 0;
    virtual int length() const = 0;
    virtual int isReversed(const SGPathSection *sections, int count);
    virtual void visit(void (*visitor)(int x, int y, void *context), void *context);
    const CGPathPoint *points() const { return m_points; }
    int pointCount() const { return m_pointCount; }
    int isForward() const { return m_isForward; }
    void setSmoothing(int smoothing) { m_smoothing = smoothing; }
    void setMinimumTurn(int minimumTurn) { m_minimumTurn = minimumTurn; }

protected:
    int setPath(const CGPathPoint *points, int count, CGPathBuffer &buffer, const CGFixedValue &offset,
                 CGPathAngleCorrection *correction, int isForward) __asm__("FUN_08d03dac");
    const CGPathPoint *point(int index) const
    {
        const CGPathPoint *point = 0;
        if (m_points && index < m_pointCount)
            point = m_isForward ? m_points + index : m_points + (m_pointCount - index) - 1;
        return point;
    }
    int isTurn(int from, int to) const;

    int m_pointCount;
    int m_minimumTurn;
    CGPathAngleCorrection *m_correction;
    int m_smoothing;
    const CGPathPoint *m_points;
    int m_isForward;
};

int angleDifference(int from, int to, int *difference);

class CGPathStepperLinear : public CGPathStepperBase {
public:
    CGPathStepperLinear();
    virtual ~CGPathStepperLinear() {}
    virtual int start(const CGPathPoint *points, int count, CGPathBuffer &buffer, const CGFixedValue &offset,
                      CGPathAngleCorrection *correction, int isForward);
    virtual int moveLabel(const CGPathBox &label, int distance, CGPathPoint *point, unsigned short *angle, unsigned char flags) __asm__("FUN_08d02028");
    virtual void moveSideways(int distance, int isAngleKept);
    virtual int move(int isAngleKept);
    virtual unsigned short angle() const;
    virtual int pixelX() const;
    virtual int pixelY() const;
    virtual int x() const;
    virtual int y() const;
    virtual void save();
    virtual void restore();
    virtual int length() const;

private:
    CGFloatValue step(const CGFloatValue &length);
    void setDirection(int deltaX, int deltaY);
    int next();
    int previous();
    void turnTo(unsigned short *angle, int isSmoothed);
    int turn(unsigned flags, int reference, unsigned short angle, unsigned short *result, int isMirrored);
    void moveBy(const CGFloatValue &deltaX, const CGFloatValue &deltaY, int isAngleKept) __asm__("FUN_08d02f3c");
    int sectionLength(int index) const;

    CGPathPosition m_position;
    CGPathPosition m_savedPosition;
};

#endif
