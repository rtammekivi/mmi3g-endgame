#ifndef CGGRTRANSFORM_H
#define CGGRTRANSFORM_H

struct SGGRPoint {
    SGGRPoint() {}
    SGGRPoint(double x, double y) : m_x(x), m_y(y) {}
    double x() const { return m_x; }
    double y() const { return m_y; }
    double operator[](int axis) const __asm__("FUN_092b25a8");
    double &operator[](int axis) __asm__("FUN_092b25f8");

    double m_x;
    double m_y;
};

struct SGGRPosition {
    SGGRPosition(int x, int y) : m_x(x), m_y(y) {}
    SGGRPosition(const SGGRPosition &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

struct SGGRBounds {
    SGGRBounds();
    void include(const SGGRPoint &point) __asm__("FUN_092b2634");

    SGGRPoint m_from;
    SGGRPoint m_to;
};

class CGGRTransform {
public:
    CGGRTransform();
    SGGRPoint operator*(const SGGRPoint &point) const __asm__("FUN_092b2114");
    SGGRPosition operator*(const SGGRPosition &position) const __asm__("FUN_092cf3d8");
    double scale() const __asm__("FUN_092cfca4");
    int hasSameScale(const CGGRTransform &other) const __asm__("FUN_092b2072");
    CGGRTransform inverse() const __asm__("FUN_092b2498");

    double m_values[2][3];
};

#endif
