/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN15CMapPerspectiveC1Ev=0x08d314ec __fpscr_values=0x09a61230 */
#include "CMapConfiguratorQNX.h"

CMapPerspective::CMapPerspective()
{
    m_tilt = 0.0f;
    m_nearPlane = 0.0f;
    m_farPlane = 0.0f;
    m_angle = 0.0f;
    m_range = 0.0f;
    m_scale = -1.0f;
}

int CMapPerspective::operator==(const CMapPerspective &other) const
{
    return m_angle == other.m_angle && m_tilt == other.m_tilt && m_nearPlane == other.m_nearPlane && m_farPlane == other.m_farPlane && m_range == other.m_range && m_scale == other.m_scale;
}
