/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-strength-reduce -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGMapRect.h"

static inline int sign(float value) { return value > 0 ? 1 : value < 0 ? -1 : 0; }

static inline int isBoth(int a, int b) { return a & b; }

int CGMapRotatedRect::contains(const CGMapRectPoint &point) const
{
    int isInside;
    float y = point.y();
    float x = point.x();
    unsigned i = 0;
    do {
        const CGMapRectPoint &a = m_corners[i++];
        const CGMapRectPoint &b = m_corners[i & 3];
        int isOutside = sign((b.x() - (float)a.x()) * (y - a.y()) - (x - a.x()) * (b.y() - (float)a.y())) > 0;
        isInside = isOutside == 0;
    } while (isBoth(i <= 3, isInside));
    return isInside;
}
