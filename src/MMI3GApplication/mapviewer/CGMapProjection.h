#ifndef CGMAPPROJECTION_H
#define CGMAPPROJECTION_H

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memset(void *to, int value, unsigned size);
double tangent(double angle) __asm__("FUN_0804bd44");
double arcTangent(double value) __asm__("FUN_0804bee8");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
int roundToInt(double value) __asm__("FUN_09259a98");
double squareRoot(double value) __asm__("FUN_08048dcc");

extern const char s_CGRCamera_cpp[] __asm__("s_09a0f820");

struct SGPolygonVector;

const double Pi = 3.14159265358979323846;

struct CGProjectionPoint {
    CGProjectionPoint() : m_x(0.0), m_y(0.0) {}
    CGProjectionPoint(double x, double y) : m_x(x), m_y(y) {}
    CGProjectionPoint(const CGProjectionPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGProjectionPoint &operator=(const CGProjectionPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int operator==(const CGProjectionPoint &other) const { return m_x == other.m_x && m_y == other.m_y; }
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct CGProjectionSize {
    CGProjectionSize() : m_width(0), m_height(0) {}
    CGProjectionSize(int width, int height) : m_width(width), m_height(height) {}
    CGProjectionSize(const CGProjectionSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    CGProjectionSize &operator=(const CGProjectionSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }
    int width() const { return m_width; }
    int height() const { return m_height; }
    int isEmpty() const { return m_width == 0 || m_height == 0; }

    int m_width;
    int m_height;
};

struct CGProjectionScale {
    CGProjectionScale(float x, float y) : m_x(x), m_y(y) {}
    CGProjectionScale(const CGProjectionScale &other) : m_x(other.m_x), m_y(other.m_y) {}

    float m_x;
    float m_y;
};

struct CGProjectionPosition {
    CGProjectionPosition(int x, int y) : m_x(x), m_y(y) {}
    CGProjectionPosition(const CGProjectionPosition &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

struct CGProjectionViewport {
    CGProjectionViewport();
    CGProjectionViewport(const CGProjectionPosition &position, const CGProjectionSize &size);
    CGProjectionViewport(const CGProjectionViewport &other);
    CGProjectionViewport &operator=(const CGProjectionViewport &other) __asm__("FUN_080bbd40");
    CGProjectionViewport &operator&=(const CGProjectionViewport &other) __asm__("FUN_08d51ac0");
    int width() const { return m_size.width(); }
    int height() const { return m_size.height(); }
    const CGProjectionSize &size() const { return m_size; }
    int left() const { return m_x; }
    int top() const { return m_y; }
    int right() const { return m_x + m_size.width(); }
    int bottom() const { return m_y + m_size.height(); }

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

struct CGMapTransform {
    CGMapTransform();
    CGMapTransform(const CGMapTransform &other)
    {
        memset(this, 0, sizeof(*this));
        *this = other;
    }
    CGMapTransform &operator=(const CGMapTransform &other)
    {
        m_values[0][0] = other.m_values[0][0];
        m_values[0][1] = other.m_values[0][1];
        m_values[0][2] = other.m_values[0][2];
        m_values[1][0] = other.m_values[1][0];
        m_values[1][1] = other.m_values[1][1];
        m_values[1][2] = other.m_values[1][2];
        return *this;
    }
    void apply(CGProjectionPoint &point) const __asm__("FUN_08d5999c");
    void reset() __asm__("FUN_08d5975c");
    void stretch(const double &x, const double &y) __asm__("FUN_08d597b4");
    int hasSameScale(const CGMapTransform &other) const __asm__("FUN_092b2072");
    CGMapTransform inverse() const __asm__("FUN_092b2498");
    CGProjectionPoint operator*(const CGProjectionPoint &point) const __asm__("FUN_092b2114");
    void translate(const CGProjectionPoint &point)
    {
        m_values[0][2] += point.x();
        m_values[1][2] += point.y();
    }
    void snapTo(const CGMapTransform &reference)
    {
        m_values[0][2] = reference.m_values[0][2] + roundToInt(m_values[0][2] - reference.m_values[0][2]);
        m_values[1][2] = reference.m_values[1][2] + roundToInt(m_values[1][2] - reference.m_values[1][2]);
    }
    void rotate(double angle)
    {
        double s = _Sin(angle, 0);
        double c = _Sin(angle, 1);
        double rotated[2][3];
        rotated[0][0] = c * m_values[0][0] - s * m_values[1][0];
        rotated[0][1] = c * m_values[0][1] - s * m_values[1][1];
        rotated[0][2] = c * m_values[0][2] - s * m_values[1][2];
        rotated[1][0] = s * m_values[0][0] + c * m_values[1][0];
        rotated[1][1] = s * m_values[0][1] + c * m_values[1][1];
        rotated[1][2] = s * m_values[0][2] + c * m_values[1][2];
        m_values[0][0] = rotated[0][0];
        m_values[0][1] = rotated[0][1];
        m_values[0][2] = rotated[0][2];
        m_values[1][0] = rotated[1][0];
        m_values[1][1] = rotated[1][1];
        m_values[1][2] = rotated[1][2];
    }
    double value(int row, int column) const
    {
        int isOutside = (row & ~1) || column < 0 || column > 2;
        if (isOutside)
            hbAssertFailed(375, s_CGRCamera_cpp);
        return m_values[row][column];
    }

    double m_values[2][3];
};

class CGProjectionCamera {
public:
    CGProjectionCamera();
    CGProjectionCamera(const CGProjectionCamera &other);
    CGProjectionCamera &operator=(const CGProjectionCamera &other) __asm__("FUN_08d30b2a");
    const CGProjectionPoint &center() const { return m_center; }
    void setOffset(const CGProjectionSize &offset) __asm__("FUN_08d30c50");

    CGProjectionPoint m_center;
    int m_offsetX;
    int m_offsetY;
    short m_rotation;
    float m_scale;
};

class CGMapProjection {
public:
    CGMapProjection(const CGProjectionSize &size, float scale);
    ~CGMapProjection();
    void update() __asm__("FUN_0933508c");
    void limitPerspective() __asm__("FUN_09334d4c");
    void adjustPerspective(const CGProjectionPerspective &step) __asm__("FUN_09334e60");
    float toPixels(float scale) const __asm__("FUN_0933502c");
    float horizontalAngle() const __asm__("FUN_093355ec");
    void setScale(float scale) __asm__("FUN_09335698");
    void setRotation(int rotation) __asm__("FUN_093356e0");
    float pitch() const __asm__("FUN_09334eda");
    float fovy() const __asm__("FUN_09334eea");
    float distance() const __asm__("FUN_09335018");
    float nearPlane() const __asm__("FUN_09334ec8");
    const CGMapTransform &transform() const __asm__("FUN_09334d26");
    void visibleCorners(SGPolygonVector *corners, int isFlat) const __asm__("FUN_09335f64");
    void toMap(CGProjectionPoint &point) const __asm__("FUN_093359cc");
    void toMap(CGProjectionPoint &point, int isFlat) const __asm__("FUN_093359e4");
    CGProjectionScale scale() const __asm__("FUN_09335788");
    void setViewport(const CGProjectionViewport &viewport) __asm__("FUN_093357d0");
    void setArea(const CGProjectionSize &size, const CGProjectionSize &offset) __asm__("FUN_0933586c");
    CGProjectionVector direction() const __asm__("FUN_093358c0");
    void fitCamera(const CGProjectionViewport &box, CGProjectionCamera &camera, int margin) const
        __asm__("FUN_09335cf4");
    float toRadians(int latitude) const __asm__("FUN_09335c60");
    CGProjectionVector position() const __asm__("FUN_09335e7c");
    const CGProjectionPoint &carOffset() const { return m_carOffset; }
    const CGProjectionViewport &viewport() const { return m_viewport; }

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
