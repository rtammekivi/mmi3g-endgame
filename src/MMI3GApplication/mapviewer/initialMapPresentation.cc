/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CMapViewportC1Ev=0x08d66b6c _ZN15CFlagLayoutListC1Ev=0x0816635c _ZN11CFlagLayoutC1Eiii=0x08d66f70 */
#include "MapPresCtrlConv.h"

CMapViewport initialViewport() __asm__("FUN_08da5d80");
CFlagLayoutList initialFlagLayouts() __asm__("FUN_08da666c");

CMapViewport initialViewport()
{
    CMapViewport viewport;
    viewport.m_mode = 0;
    viewport.m_scale = 300000.0f;
    viewport.m_x = 0;
    viewport.m_y = 0;
    viewport.m_active = 0;
    viewport.m_width = 0;
    viewport.m_height = 0;
    return viewport;
}

CFlagLayoutList initialFlagLayouts()
{
    CFlagLayoutList layouts;
    layouts.append(CFlagLayout(0, 4, 5));
    layouts.append(CFlagLayout(1, 9, 9));
    layouts.append(CFlagLayout(2, 1, 3));
    layouts.append(CFlagLayout(3, 11, 11));
    layouts.append(CFlagLayout(4, 3, 6));
    layouts.append(CFlagLayout(5, 13, 13));
    return layouts;
}
