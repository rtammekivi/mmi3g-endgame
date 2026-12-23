#ifndef CGMAPPROJECTION_H
#define CGMAPPROJECTION_H

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
double tangent(double angle) __asm__("FUN_0804bd44");
double arcTangent(double value) __asm__("FUN_0804bee8");
double squareRoot(double value) __asm__("FUN_08048dcc");

extern const char s_CGRCamera_cpp[] __asm__("s_09a0f820");

const double Pi = 3.14159265358979323846;

struct CGProjectionPoint {
    CGProjectionPoint() : m_x(0.0), m_y(0.0) {}
    CGProjectionPoint(double x, double y) : m_x(x), m_y(y) {}
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct CGProjectionSize {
    CGProjectionSize() : m_width(0), m_height(0) {}
    CGProjectionSize(const CGProjectionSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    CGProjectionSize &operator=(const CGProjectionSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct CGProjectionScale {
    CGProjectionScale(float x, float y) : m_x(x), m_y(y) {}
    CGProjectionScale(const CGProjectionScale &other) : m_x(other.m_x), m_y(other.m_y) {}

    float m_x;
    float m_y;
};

struct CGProjectionViewport {
    CGProjectionViewport();
    CGProjectionViewport &operator=(const CGProjectionViewport &other) __asm__("FUN_080bbd40");
    int width() const { return m_size.width(); }
    int height() const { return m_size.height(); }
    const CGProjectionSize &size() const { return m_size; }

    int m_x;
    int m_y;
    CGProjectionSize m_size;
};

struct CGProjectionPerspective {
    float m_fovy;
    float m_pitch;
    float m_nearPlane;
    float m_farPlane;
    float m_distance;
    float m_height;
};

struct CGProjectionVector {
    CGProjectionVector() {}
    CGProjectionVector(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }

    float m_x;
    float m_y;
    float m_z;
};

class CGMapTransform {
public:
    CGMapTransform();
    const double *operator[](int row) const { return m_values[row]; }

private:
    double m_values[2][3];
};

class CGProjectionCamera {
public:
    CGProjectionCamera();
    const CGProjectionPoint &center() const { return m_center; }

    CGProjectionPoint m_center;
    int m_offsetX;
    int m_offsetY;
    short m_rotation;
    float m_scale;
};

class CGMapProjection {
public:
    CGMapProjection(const CGProjectionSize &size, float scale);
    void limitPerspective() __asm__("FUN_09334d4c");
    void adjustPerspective(const CGProjectionPerspective &step) __asm__("FUN_09334e60");
    float toPixels(float scale) const __asm__("FUN_0933502c");
    float horizontalAngle() const __asm__("FUN_093355ec");
    void setScale(float scale) __asm__("FUN_09335698");
    void setRotation(int rotation) __asm__("FUN_093356e0");
    CGProjectionScale scale() const __asm__("FUN_09335788");
    void setViewport(const CGProjectionViewport &viewport) __asm__("FUN_093357d0");
    void setArea(const CGProjectionSize &size, const CGProjectionSize &offset) __asm__("FUN_0933586c");
    CGProjectionVector direction() const __asm__("FUN_093358c0");
    float toRadians(int latitude) const __asm__("FUN_09335c60");
    CGProjectionVector position() const __asm__("FUN_09335e7c");

private:
    float m_pitch;
    float m_heading;
    float m_fovy;
    float m_nearPlane;
    CGMapTransform m_transform;
    CGMapTransform m_inverse;
    CGProjectionCamera m_camera;
    double m_pixelSize;
    CGProjectionSize m_size;
    CGProjectionViewport m_viewport;
    CGProjectionSize m_areaSize;
    CGProjectionSize m_areaOffset;
    CGMapTransform m_translation;
    float m_scale;
    CGProjectionPoint m_carOffset;
    float m_farPlane;
    float m_distance;
    float m_height;
    float m_longitudeScale;
};

#endif
