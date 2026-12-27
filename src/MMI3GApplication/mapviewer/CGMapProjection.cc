/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14CGMapTransformC1Ev=0x08d59844 _ZN18CGProjectionCameraC1Ev=0x08d30aa4 _ZN20CGProjectionViewportC1Ev=0x080bbd60 _ZN15CGMapProjectionC1ERK16CGProjectionSizef=0x09334efc _ZN18CGProjectionMatrixC1Ev=0x093c6644 div=0x0804cd74 printf=0x08048fc4 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CGMapProjection.h"

struct div_t {
    int quot;
    int rem;
};

extern "C" div_t div(int numerator, int denominator);
extern "C" int printf(const char *format, ...);
void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");

extern const CHBTraceInfo traceLimitPerspective __asm__("d_09d8a838");
extern const char s_perspective[] __asm__("s_09a0f7fc");
extern const char s_errorFormat[] __asm__("s_09a0f8d8");
extern const char s_setToZero[] __asm__("s_09a0f8cc");
extern const char s_line[] __asm__("d_09a0f8fc");

void CGMapProjection::limitPerspective()
{
    CHBTrace trace(&traceLimitPerspective);
    if (m_fovy > 170.0f)
        m_fovy = 170.0f;
    if (m_fovy < 10.0f)
        m_fovy = 10.0f;
    if (m_pitch > 90.0f)
        m_pitch = 90.0f;
    if (m_pitch < 0.0f)
        m_pitch = 0.0f;
    if (m_nearPlane < 1.0f)
        m_nearPlane = 1.0f;
    if (m_farPlane < 1.0f)
        m_farPlane = 1.0f;
    if (m_distance < 1.0f)
        m_distance = 1.0f;
    trace.info(s_perspective, m_fovy, m_pitch, m_farPlane);
}

void CGMapProjection::adjustPerspective(const CGProjectionPerspective &step)
{
    m_pitch += step.m_pitch;
    m_fovy += step.m_fovy;
    m_nearPlane += step.m_nearPlane;
    m_farPlane += step.m_farPlane;
    m_distance += step.m_distance;
    m_height += step.m_height;
    limitPerspective();
}

CGMapProjection::CGMapProjection(const CGProjectionSize &size, float scale)
    : m_pitch(56.0f), m_heading(0.0f), m_fovy(40.0f), m_nearPlane(100.0f), m_pixelSize(1.0), m_size(size), m_scale(scale),
      m_farPlane(960.0f), m_distance(1.0f), m_height(-1.0f), m_longitudeScale(1.0f)
{
}

float CGMapProjection::toPixels(float scale) const
{
    float size = m_scale * scale;
    if (size != 0.0f)
        return m_size.width() / size;
    hbAssertFailed(426, s_CGRCamera_cpp);
    return 1.0f;
}

float CGMapProjection::horizontalAngle() const
{
    double aspect = (float)m_viewport.width() / (float)m_viewport.height();
    return arcTangent(aspect * tangent(m_fovy * Pi / 360.0)) * 360.0 / Pi;
}

void CGMapProjection::setScale(float scale)
{
    m_camera.m_scale = scale;
    m_pixelSize = 1.0f / toPixels(scale);
}

void CGMapProjection::setRotation(int rotation)
{
    if (rotation < 0) {
        div_t parts = div(-rotation, 360);
        short turns = parts.quot;
        if (parts.rem > 0)
            turns++;
        m_camera.m_rotation = rotation + turns * 360;
    } else {
        m_camera.m_rotation = rotation % 360;
    }
}

CGProjectionScale CGMapProjection::scale() const
{
    float width = m_size.width();
    return CGProjectionScale(m_scale, m_scale / width * m_size.height());
}

void CGMapProjection::setViewport(const CGProjectionViewport &viewport)
{
    if (viewport.size().width() == 0 || viewport.size().height() == 0) {
        CHBString message;
        message.format(s_errorFormat, s_CGRCamera_cpp, 439, s_setToZero);
        hbSyslog(0, 1, message.c_str());
        printf(s_line, message.c_str());
    }
    m_viewport = viewport;
}

void CGMapProjection::setArea(const CGProjectionSize &size, const CGProjectionSize &offset)
{
    m_areaSize = size;
    m_areaOffset = offset;
}

float CGMapProjection::toRadians(int latitude) const
{
    return latitude / 20000000.0f * Pi;
}

class CGProjectionMatrix {
public:
    CGProjectionMatrix();
    CGProjectionMatrix(const CGProjectionMatrix &other);
    void setRotationZ(float angle) __asm__("FUN_093c6534");
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    CGProjectionMatrix operator*(const CGProjectionMatrix &other) const __asm__("FUN_093c6660");
    CGProjectionVector operator*(const CGProjectionVector &vector) const __asm__("FUN_093c69d4");

private:
    float m_values[4][4];
};

static inline CGProjectionMatrix rotationZ(float angle)
{
    CGProjectionMatrix matrix;
    matrix.setRotationZ(angle);
    return matrix;
}

static inline CGProjectionMatrix rotationX(float angle)
{
    CGProjectionMatrix matrix;
    matrix.setRotationX(angle);
    return matrix;
}

CGProjectionVector CGMapProjection::direction() const
{
    return (rotationZ((float)(m_heading / 180.0f * Pi)) * rotationX((float)(m_pitch / 180.0f * Pi))) *
           CGProjectionVector(0.0f, 0.0f, -1.0f);
}
