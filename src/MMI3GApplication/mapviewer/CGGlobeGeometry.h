#ifndef CGGLOBEGEOMETRY_H
#define CGGLOBEGEOMETRY_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGlobeRenderer[] __asm__("s_09a094c0");

struct SGGlobePosition {
    SGGlobePosition() : m_x(0), m_y(0) {}
    SGGlobePosition(double x, double y) : m_x(x), m_y(y) {}
    SGGlobePosition(const SGGlobePosition &other) : m_x(other.m_x), m_y(other.m_y) {}
    SGGlobePosition &operator=(const SGGlobePosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

template <class T> struct SGGlobeOffset {
    SGGlobeOffset() {}
    SGGlobeOffset(const SGGlobeOffset &other) : m_x(other.m_x), m_y(other.m_y) {}

    T m_x;
    T m_y;
};

struct SGGlobeArea {
    SGGlobeArea();
    SGGlobeArea(const SGGlobeArea &other);
    SGGlobeArea(const SGGlobePosition &position, const SGGlobePosition &size);
    SGGlobeArea &operator=(const SGGlobeArea &other) __asm__("FUN_092e6a08");
    SGGlobeArea &normalize() __asm__("FUN_092e6944");
    SGGlobeArea &intersect(const SGGlobeArea &other) __asm__("FUN_092e6a54");
    int isEmpty() const { return m_size.x() == 0 || m_size.y() == 0; }
    double left() const { return m_position.x(); }
    double top() const { return m_position.y(); }
    double right() const { return m_position.x() + m_size.x(); }
    double bottom() const { return m_position.y() + m_size.y(); }

    SGGlobePosition m_position;
    SGGlobePosition m_size;
};

struct SGGlobeRect {
    SGGlobeRect &operator=(const SGGlobeRect &other) __asm__("FUN_092e27d0");
    SGGlobeRect &normalize() __asm__("FUN_092e5468");

    float m_x;
    float m_y;
    float m_width;
    float m_height;
};

struct SGGlobeKnot {
    SGGlobeKnot();
    SGGlobeKnot(const SGGlobeKnot &other);
    SGGlobeKnot &operator=(const SGGlobeKnot &other) __asm__("FUN_092e59b8");

    SGGlobePosition m_position;
    int m_16;
    int m_20;
};

struct SGGlobeKey {
    SGGlobeKey();
    SGGlobeKey(const float &time, const SGGlobeKnot &knot);

    float m_time;
    SGGlobeKnot m_knot;
};

class CGGlobeVector {
public:
    enum { Size = 4 };

    CGGlobeVector()
    {
        for (int i = 0; i < Size; i++)
            m_values[i] = 0;
    }
    CGGlobeVector(float x, float y, float z, const float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    CGGlobeVector(float x, float y, float z)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = 1.0f;
    }
    CGGlobeVector(const CGGlobeVector &other);
    CGGlobeVector &operator=(const CGGlobeVector &other)
    {
        if (&other != this) {
            for (int i = 0; i < Size; i++)
                m_values[i] = other[i];
        }
        return *this;
    }
    const float &operator[](unsigned index) const
    {
        if (index >= Size)
            hbAssertFailed(331, fileCGGlobeRenderer);
        return m_values[index];
    }
    float x() const { return m_values[0]; }
    float y() const { return m_values[1]; }
    float z() const { return m_values[2]; }
    void normalize();
    CGGlobeVector difference(const CGGlobeVector &other) const;
    CGGlobeVector cross(const CGGlobeVector &other) const;
    float dot(const CGGlobeVector &other) const;
    CGGlobeVector operator-(const CGGlobeVector &other) const __asm__("FUN_092e4834");
    CGGlobeVector operator-() const { return CGGlobeVector(-m_values[0], -m_values[1], -m_values[2]); }
    CGGlobeVector operator+(const CGGlobeVector &other) const
    {
        return CGGlobeVector(m_values[0] + other[0], m_values[1] + other[1], m_values[2] + other[2]);
    }
    CGGlobeVector operator*(float factor) const
    {
        return CGGlobeVector(m_values[0] * factor, m_values[1] * factor, m_values[2] * factor);
    }
    CGGlobeVector &operator*=(const CGGlobeVector &other)
    {
        m_values[0] *= other[0];
        m_values[1] *= other[1];
        m_values[2] *= other[2];
        m_values[3] *= other[3];
        return *this;
    }

private:
    float m_values[Size];
};

float squareRoot(float value) __asm__("FUN_08049788");

inline CGGlobeVector CGGlobeVector::difference(const CGGlobeVector &other) const
{
    return CGGlobeVector(m_values[0] - other.m_values[0], m_values[1] - other.m_values[1], m_values[2] - other.m_values[2]);
}

inline CGGlobeVector CGGlobeVector::cross(const CGGlobeVector &other) const
{
    return CGGlobeVector(y() * other.z() - other.y() * z(), z() * other.x() - other.z() * x(), x() * other.y() - other.x() * y());
}

inline float CGGlobeVector::dot(const CGGlobeVector &other) const
{
    return m_values[0] * other.m_values[0] + m_values[1] * other.m_values[1] + m_values[2] * other.m_values[2];
}

inline void CGGlobeVector::normalize()
{
    float length = squareRoot(x() * x() + y() * y() + z() * z());
    for (unsigned i = 0; i < 3; i++)
        m_values[i] /= length;
    m_values[3] = 1.0f;
}

struct SGGlobePlane {
    SGGlobePlane() : m_distance(0) {}
    void set(const CGGlobeVector &first, const CGGlobeVector &origin, const CGGlobeVector &second) __asm__("FUN_092e59f0");

    CGGlobeVector m_normal;
    CGGlobeVector m_origin;
    float m_distance;
};

struct SGGlobeAngles {
    SGGlobeAngles() : m_x(0), m_y(0) {}
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

class CGGlobeFrustum {
public:
    enum { PlaneCount = 6 };

    CGGlobeFrustum();
    inline void setPerspective(float angle, float aspect, float nearPlane, float farPlane);
    void setScale(const CGGlobeVector &scale) __asm__("FUN_092e4730");
    void setView(const CGGlobeVector &origin, const CGGlobeVector &direction, const CGGlobeVector &up) __asm__("FUN_092e5c5c");

private:
    SGGlobePlane m_planes[PlaneCount];
    SGGlobeAngles m_nearSize;
    SGGlobeAngles m_farSize;
    float m_near;
    float m_far;
    CGGlobeVector m_origin;
    CGGlobeVector m_scale;
    SGGlobeAngles m_offset;
};

#endif
