/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN12CGDrawMatrixC2Ev=0x093c6644 */
#include "CGGlobeRenderer.h"

float roundUp(float value) __asm__("FUN_0804c594");

struct SGFacePosition {
    SGFacePosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }

    float m_x;
    float m_y;
    float m_z;
};

class CGDrawMatrix {
public:
    CGDrawMatrix();
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    SGFacePosition operator*(const SGFacePosition &position) const __asm__("FUN_093c69d4");

private:
    float m_values[4][4];
};

class CGRotationMatrix : public CGDrawMatrix {
public:
    CGRotationMatrix(float angle) { setRotationX(angle); }
};

void CGGlobeRenderer::updateVisibleArea(const float distance, const float bottom, const float top, const float near,
                                        const float far, const float height)
{
    SGFacePosition camera(0, 0, distance);
    CGRotationMatrix rotation(tilt(m_projection) / 180.0f * 3.141592653589793);
    SGFacePosition eye = rotation * camera;
    SGFacePosition low = rotation * SGFacePosition(0, near, bottom);
    SGFacePosition high = rotation * SGFacePosition(0, -near, -top);
    float lower = eye.y() + eye.z() * (low.z() / low.y());
    float upper;
    if (eye.z() * high.z() <= far * high.y()) {
        upper = height;
    } else {
        upper = high.z() / high.y() * eye.z() + eye.y();
        if (upper > height)
            upper = height;
    }
    m_7548 = far - distance;
    int width = (int)roundUp(m_context.m_device->m_size.m_x * (-upper * eye.y() / camera.z() + camera.z()) / camera.z());
    int lowerWidth = (int)roundUp(m_context.m_device->m_size.m_x * (camera.z() - lower * eye.y() / camera.z()) / camera.z());
    m_visibleRect.setHeight((int)roundUp(upper - lower));
    float total = m_context.m_device->m_size.m_x;
    float margin = 1.0f - width / total;
    m_visibleRect.m_origin = CScreenPoint((int)(margin * static_cast<const CGGlobeCamera *>(m_projection)->offset().x()),
                                          (int)(static_cast<const CGGlobeCamera *>(m_projection)->offset().y() - upper));
    m_visibleRect.setWidth(width);
    m_3380 = lowerWidth;
}
