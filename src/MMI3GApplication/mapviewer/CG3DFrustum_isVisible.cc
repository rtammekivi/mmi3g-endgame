/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

int CG3DFrustum::isVisible(const SG3DVertex &point, double margin) const
{
    for (int i = 0; i < PlaneCount; i++) {
        const SG3DPlane &plane = m_planes[i];
        if (plane.m_distance + (plane.m_normal.m_values[0] * point.m_values[0] + plane.m_normal.m_values[1] * point.m_values[1] + plane.m_normal.m_values[2] * point.m_values[2]) < -margin)
            return 0;
    }
    return 1;
}
