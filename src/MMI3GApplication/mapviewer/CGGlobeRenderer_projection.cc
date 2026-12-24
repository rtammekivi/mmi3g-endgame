/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN12CGDrawMatrixC1Ev=0x093c6644 */
#include "CG2DOverlay.h"

extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glLoadMatrixf(const float *matrix) __asm__("FUN_0804ada0");
extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

enum { GL_MODELVIEW = 0x1700, GL_PROJECTION = 0x1701 };

struct SGFacePosition {
    SGFacePosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    SGFacePosition operator-() const __asm__("FUN_093c7584");

    float m_x;
    float m_y;
    float m_z;
};

class CGDrawMatrix {
public:
    CGDrawMatrix();
    CGDrawMatrix(const CGDrawMatrix &other);
    CGDrawMatrix &operator=(const CGDrawMatrix &other) __asm__("FUN_093c63da");
    CGDrawMatrix operator*(const CGDrawMatrix &other) const __asm__("FUN_093c6660");
    const float *values() const { return m_values[0]; }
    void setPerspective(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_093c67ac");
    void setTranslation(const SGFacePosition &offset) __asm__("FUN_093c6734");
    void setRotationX(float angle) __asm__("FUN_093c65bc");

private:
    float m_values[4][4];
};

static inline CGDrawMatrix translation(const SGFacePosition &offset)
{
    CGDrawMatrix matrix;
    matrix.setTranslation(offset);
    return matrix;
}

static inline CGDrawMatrix rotationX(float angle)
{
    CGDrawMatrix rotation;
    rotation.setRotationX(angle);
    return rotation;
}

void CGGlobeRenderer::beginProjection(float distance, float left, float right, float bottom, float top, float near, float far)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, m_context.surface()->visibleSize().height() - m_context.surface()->size().height(), m_context.surface()->size().width(),
        m_context.surface()->size().height());
    if (m_isFlat) {
        glLoadIdentity();
        setOrthogonalProjection(left, right, bottom, top, near, far);
    } else {
        CGDrawMatrix matrix;
        matrix.setPerspective(left, right, bottom, top, near, far * 4.0f);
        glLoadMatrixf(matrix.values());
    }
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    CGDrawMatrix view;
    SGFacePosition position(0, 0, distance);
    view = view * translation(-position);
    float angle = tilt(m_projection) / -180.0f * 3.141592653589793;
    CGDrawMatrix rotation;
    rotation.setRotationX(angle);
    view = view * rotation;
    glLoadMatrixf(view.values());
}
