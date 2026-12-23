/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGDrawMatrixC1Ev=0x093c6644 _FSin=0x0804a10c __fpscr_values=0x09a61230 */
#include "CHBTrace.h"

extern const CHBTraceInfo drawContextTrace __asm__("d_09d89034");
extern const char texturedFaceFile[] __asm__("s_09a02390");

extern "C" float _FSin(float angle, unsigned quadrant);
double sqrt(double value) __asm__("FUN_08048dcc");
double tan(double value) __asm__("FUN_0804bd44");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

const double DegreesPerRadian = 57.29577951308232;

struct SGFacePosition {
    SGFacePosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    SGFacePosition(const SGFacePosition &other) : m_x(other.m_x), m_y(other.m_y), m_z(other.m_z) {}
    SGFacePosition operator-() const __asm__("FUN_093c7584");

    float m_x;
    float m_y;
    float m_z;
};

class CGFaceVector {
public:
    CGFaceVector(float x, float y, float z, float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    CGFaceVector &operator=(const CGFaceVector &other)
    {
        if (&other != this)
            for (int i = 0; i < 4; i++)
                m_values[i] = other[i];
        return *this;
    }
    float operator[](unsigned index) const
    {
        if (index > 3)
            hbAssertFailed(331, texturedFaceFile);
        return m_values[index];
    }

private:
    float m_values[4];
};

class CGDrawMatrix {
public:
    CGDrawMatrix();
    CGDrawMatrix(const CGDrawMatrix &other);
    CGDrawMatrix &operator=(const CGDrawMatrix &other) __asm__("FUN_093c63da");
    CGDrawMatrix operator*(const CGDrawMatrix &other) const __asm__("FUN_093c6660");
    void set(unsigned row, unsigned column, float value) __asm__("FUN_093c640c");
    void setPerspective(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_093c67ac");
    void setTranslation(const SGFacePosition &offset) __asm__("FUN_093c6734");
    void setScale(float x, float y, float z) __asm__("FUN_093c64d4");
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    void setRotationZ(float angle) __asm__("FUN_093c6534");

private:
    float m_values[4][4];
};

static inline CGDrawMatrix translation(const SGFacePosition &offset)
{
    CGDrawMatrix matrix;
    matrix.setTranslation(offset);
    return matrix;
}

static inline CGDrawMatrix scaling(float x, float y, float z)
{
    CGDrawMatrix matrix;
    matrix.setScale(x, y, z);
    return matrix;
}

static inline CGDrawMatrix rotationX(float angle)
{
    CGDrawMatrix matrix;
    matrix.setRotationX(angle);
    return matrix;
}

static inline CGDrawMatrix rotationZ(float angle)
{
    CGDrawMatrix matrix;
    matrix.setRotationZ(angle);
    return matrix;
}

struct CGMapPosition {
    double m_x;
    double m_y;
};

struct CGMapPoint {
    int m_x;
    int m_y;
};

struct CGMapArea {
    CGMapPoint m_origin;
    CGMapPoint m_extent;
};

struct CGMapViewCamera {
    CGMapPosition m_center;
    CGMapPoint m_offset;
    short m_rotation;
    float m_scale;
};

class CGMapProjection {
public:
    const double *translationMatrix() const __asm__("FUN_09334d26");
    float nearPlane() const __asm__("FUN_09334ec8");
    float distance() const __asm__("FUN_09334eda");
    float angle() const __asm__("FUN_09334eea");
    float farPlane() const __asm__("FUN_09335018");
    double scale() const
    {
        const double *matrix = translationMatrix();
        return sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    }
    const CGMapViewCamera &camera() const { return m_camera; }
    const CGMapArea &viewport() const { return m_viewport; }
    const CGMapPosition &carOffset() const { return m_carOffset; }

private:
    char m_0[112];
    CGMapViewCamera m_camera;
    char m_144[16];
    CGMapArea m_viewport;
    char m_176[68];
    CGMapPosition m_carOffset;
};

struct CGMapRenderTarget {
    CGMapPoint m_origin;
    int m_8[4];
    CGMapPoint m_size;
};

class CGMapDrawContext {
public:
    void begin(const CGMapProjection &projection, const CGMapRenderTarget &target, int isExact, float pixelRatio) __asm__("FUN_092af280");

private:
    int m_0;
    int m_4;
    float m_pixelScale;
    float m_yaw;
    float m_16[9];
    CGFaceVector m_direction;
    float m_68[39];
    float m_referenceDepth;
    int m_228[6];
    CGDrawMatrix m_view;
    CGFaceVector m_area;
};

void CGMapDrawContext::begin(const CGMapProjection &projection, const CGMapRenderTarget &target, int isExact, float pixelRatio)
{
    CHBTrace trace(&drawContextTrace);
    m_pixelScale = 1.0 / projection.scale();
    float width = projection.viewport().m_extent.m_x;
    float height = projection.viewport().m_extent.m_y;
    float angle = projection.angle();
    float focus = height / (2.0 * tan(angle / (2.0 * DegreesPerRadian)));
    float farPlane = projection.farPlane();
    m_referenceDepth = focus;
    float pitch = 0;
    if (!isExact)
        pitch = projection.distance();
    m_direction = CGFaceVector(_FSin(m_yaw / 57.295776f, 1), _FSin(m_yaw / 57.295776f, 0), _FSin(pitch / 57.295776f, 1), _FSin(pitch / 57.295776f, 0));
    float nearPlane = projection.nearPlane();
    const CGMapPosition &offset = projection.carOffset();
    float end = focus + farPlane;
    float depth = nearPlane;
    if (isExact)
        depth = focus;
    CGDrawMatrix clip;
    float bottom = depth * (-height + offset.m_y) / focus;
    float top = depth * offset.m_y / focus;
    float left = depth * -offset.m_x / focus;
    float right = depth * (width - offset.m_x) / focus;
    if (isExact) {
        clip.set(0, 0, 2.0f / (right - left));
        clip.set(1, 1, 2.0f / (top - bottom));
        clip.set(2, 2, -2.0f / (end - nearPlane));
        clip.set(0, 3, -(right + left) / (right - left));
        clip.set(1, 3, -(top + bottom) / (top - bottom));
        clip.set(2, 3, -(end + nearPlane) / (end - nearPlane));
    } else {
        clip.setPerspective(left, right, bottom, top, nearPlane, end);
    }
    CGDrawMatrix view;
    SGFacePosition eye(0, 0, focus);
    view = view * translation(-eye);
    CGDrawMatrix tilt = rotationX(-pitch / DegreesPerRadian);
    view = view * tilt;
    view = view * translation(SGFacePosition(0, 0, -pixelRatio));
    const CGMapViewCamera &camera = projection.camera();
    float scale = projection.scale();
    view = view * scaling(scale, scale, scale);
    view = view * rotationZ(camera.m_rotation / DegreesPerRadian);
    view = view * translation(SGFacePosition(-static_cast<float>(camera.m_center.m_x), -static_cast<float>(camera.m_center.m_y), 0));
    m_view = clip * view;
    m_area = CGFaceVector(0, target.m_size.m_y - target.m_origin.m_y, target.m_origin.m_x, target.m_origin.m_y);
}
