/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 _ZTV13CGTexRenderer=0x09a0c524 _ZTV9CGAGLBase=0x0982fdb4 _ZTV8CGAGLQnx=0x0982eb3c _ZN13CGTexRendererC1EP12CGSurfaceQnxP16CGGRTileRendererRK8CGAGLQnx=0x09312440 _ZN16CGShadowImageMapC1ERKS_=0x0931242c _ZN17CGPointerListBaseC2Ev=0x0805f2ec */
#include "CGTexRenderer.h"

CGTexRenderer::CGTexRenderer(CGSurfaceQnx *device, CGGRTileRenderer *tiles, const CGAGLQnx &graphics)
    : m_tiles(tiles), m_pattern(0), m_device(device), m_scale(0), m_graphics(graphics)
{
}
