/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CMapPerspectiveC1Efffff=0x08d31520 */

#include "CMapConfiguratorQNX.h"

CMapPerspective::CMapPerspective(float angle, float tilt, float nearPlane, float farPlane, float range)
{
    m_angle = angle;
    m_tilt = tilt;
    m_nearPlane = nearPlane;
    m_farPlane = farPlane;
    m_range = range;
    m_scale = -1;
}
