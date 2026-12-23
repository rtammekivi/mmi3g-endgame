/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGMapProjection.h"

CGProjectionVector CGMapProjection::position() const
{
    double height = m_viewport.height();
    double distance = height / (2.0 * tangent(m_fovy * Pi / 360.0));
    distance /= squareRoot(m_transform.m_values[0][0] * m_transform.m_values[0][0] + m_transform.m_values[1][0] * m_transform.m_values[1][0]);
    CGProjectionVector direction = this->direction();
    return CGProjectionVector(m_camera.center().x() - direction.x() * distance, m_camera.center().y() - direction.y() * distance,
        -direction.z() * distance);
}
