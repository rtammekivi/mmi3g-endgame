/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _FTan=0x0804c5b0 _ZN12CGDrawMatrixC1Ev=0x093c6644 */
#include "CG25DRenderer2.h"
#include "CGFaceRenderer.h"

extern "C" float _FTan(float angle);

class CGDrawMatrix {
public:
    CGDrawMatrix();
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    SGFacePosition operator*(const SGFacePosition &position) const __asm__("FUN_093c69d4");

private:
    float m_values[4][4];
};

void CG25DRenderer2::transform(SGGlobePosition &position) const
{
    float width = m_surfaceArea.size().width();
    float height = m_surfaceArea.size().height();
    float offsetX = m_camera.offset().m_x;
    float offsetY = m_camera.offset().m_y;
    float x = position.m_x - offsetX;
    float y = position.m_y - offsetY;
    float slope = _FTan(m_camera.angle() / 360.0f * 3.14159265358979323846);
    float aspect = width / height;
    float depth = width * 0.5f / (aspect * slope);
    float eye = m_camera.height() + depth;
    float tilt = m_camera.distance() / -180.0f * 3.14159265358979323846;
    CGDrawMatrix rotation;
    rotation.setRotationX(tilt);
    SGFacePosition origin = rotation * SGFacePosition(0, 0, depth);
    SGFacePosition direction = rotation * SGFacePosition(x, y, -depth);
    float ratio = origin.z() * depth < -direction.z() * eye ? -origin.z() / direction.z() : eye / depth;
    position.m_x = origin.x() + direction.x() * ratio + offsetX;
    position.m_y = origin.y() + ratio * direction.y() + offsetY;
    m_camera.fromMap(position);
}
