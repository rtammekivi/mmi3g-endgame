/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "MapPresCtrl.h"

int MapPresCtrl::roundToInt(double value)
{
    if (value < 0.0)
        return (int)(value - 0.5);
    return (int)(value + 0.5);
}
