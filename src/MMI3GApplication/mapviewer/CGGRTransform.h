#ifndef CGGRTRANSFORM_H
#define CGGRTRANSFORM_H

extern "C" void *memset(void *data, int value, unsigned size);
extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

struct SGGRPoint {
    SGGRPoint() {}
    SGGRPoint(double x, double y) : m_x(x), m_y(y) {}
    SGGRPoint &operator=(const SGGRPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    double x() const { return m_x; }
    double y() const { return m_y; }
    double operator[](int axis) const __asm__("FUN_092b25a8");
    double &operator[](int axis) __asm__("FUN_092b25f8");

    double m_x;
    double m_y;
};

class CGGRScale {
public:
    CGGRScale() : m_value(0) {}
    ~CGGRScale() {}
    CGGRScale(double value) : m_value(value) {}
    CGGRScale &operator=(const CGGRScale &other)
    {
        m_value = other.m_value;
        return *this;
    }
    float value() const { return m_value; }

private:
    float m_value;
};

struct SGGRPosition {
    SGGRPosition() {}
    SGGRPosition(int x, int y) : m_x(x), m_y(y) {}
    SGGRPosition(const SGGRPosition &other) : m_x(other.m_x), m_y(other.m_y) {}
    SGGRPosition &operator=(const SGGRPosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct SGGRBounds {
    SGGRBounds();
    void include(const SGGRPoint &point) __asm__("FUN_092b2634");

    SGGRPoint m_from;
    SGGRPoint m_to;
};

struct SGGRVector {
    SGGRVector(float x, float y) : m_x(x), m_y(y) {}
    SGGRVector(const SGGRVector &other) : m_x(other.m_x), m_y(other.m_y) {}

    float m_x;
    float m_y;
};

class CGGRTransform {
public:
    CGGRTransform();
    CGGRTransform(const CGGRTransform &other)
    {
        memset(m_values, 0, sizeof(m_values));
        *this = other;
    }
    CGGRTransform &operator=(const CGGRTransform &other)
    {
        m_values[0][0] = other.m_values[0][0];
        m_values[0][1] = other.m_values[0][1];
        m_values[0][2] = other.m_values[0][2];
        m_values[1][0] = other.m_values[1][0];
        m_values[1][1] = other.m_values[1][1];
        m_values[1][2] = other.m_values[1][2];
        return *this;
    }
    SGGRPoint operator*(const SGGRPoint &point) const __asm__("FUN_092b2114");
    SGGRPosition operator*(const SGGRPosition &position) const __asm__("FUN_092cf3d8");
    CGGRTransform operator*(const CGGRTransform &other) const __asm__("FUN_08d5986c");
    SGGRVector operator*(const SGGRVector &vector) const __asm__("FUN_092e0da0");
    void operator*=(const double &factor) __asm__("FUN_092d2fa8");
    double scaleX() const __asm__("FUN_092cfc54");
    double scaleY() const __asm__("FUN_092cfc7c");
    double scale() const __asm__("FUN_092cfca4");
    int hasSameScale(const CGGRTransform &other) const __asm__("FUN_092b2072");
    CGGRTransform inverse() const __asm__("FUN_092b2498");

    float lineScale() const { return sqrt(m_values[0][0] * m_values[0][0] + m_values[1][0] * m_values[1][0]); }

    double m_values[2][3];
};

#endif
