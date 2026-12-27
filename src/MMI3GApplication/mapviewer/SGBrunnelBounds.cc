/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CG3DBrunnelMgr.h"

int SGBrunnelBounds::contains(const SGBrunnelPosition &position) const
{
    int result = 0;
    if (!(m_left > position.x()) && !(position.x() > m_right) && !(position.y() < m_bottom) && !(position.y() > m_top))
        result = 1;
    return result;
}
