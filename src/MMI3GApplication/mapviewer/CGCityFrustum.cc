/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGCityFrustum.h"

int CGCityFrustum::intersects(const CGSceneryPoint &centre, unsigned short &planes, float radius) const
{
    if (planes) {
        for (int i = 0; i < 6; i++) {
            float distance = m_planes[i].distance(centre);
            if (distance < -radius)
                return 0;
            if (distance > radius)
                planes &= ~(1 << i);
        }
    }
    return 1;
}

int CGCityFrustum::intersects(const CGSceneryPoint &centre, float radius) const
{
    for (int i = 0; i < 6; i++) {
        if (m_planes[i].distance(centre) < -radius)
            return 0;
    }
    return 1;
}
