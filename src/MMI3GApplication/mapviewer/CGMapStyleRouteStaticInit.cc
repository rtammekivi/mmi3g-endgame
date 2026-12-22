/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CGMapStyleRangeD1Ev=0x0926a294 _ZN15CGMapStyleColorD1Ev=0x0926a286 */
#include "CGMapStyleGroup.h"

extern CGMapStyleGroup defaultRouteStyle __asm__("d_09d83c50");

void staticInitCGMapStyleRoute(int initialize, int priority) __asm__("FUN_0926b61c");

void staticInitCGMapStyleRoute(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        defaultRouteStyle.construct();
    if (int now = priority == 0xffff && initialize == 0)
        defaultRouteStyle.~CGMapStyleGroup();
}
