/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-cse-skip-blocks -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN22CGGRFramebufferBackendC2Ei=0x0933015c _ZTV30CGGR25DFramebufferBackendFixed=0x09a0f0a8 _ZN30CGGR25DFramebufferBackendFixed19s_defaultLineDrawerE=0x09a0f194 _ZN30CGGR25DFramebufferBackendFixedC1Ev=0x0932a318 _ZN9CGMatrix4C1Ev=0x093c6644 _ZN19CGGRPerspectiveClipC1Ev=0x09328cf8 _ZN15CGMapProjectionC1ERK16CGProjectionSizef=0x09334efc */
extern const char backendFile[] __asm__("s_09a0f170");
#define POINTBUFFER_FILE backendFile
#include "CGGR25DFramebufferBackendFixed.h"

CGGR25DFramebufferBackendFixed::CGGR25DFramebufferBackendFixed()
    : CGGRFramebufferBackend(21), m_height(0), m_points(backendFile), m_drawLine(s_defaultLineDrawer), m_current(&m_modelView),
      m_projection(CGProjectionSize(-1, -1), 1.0f), m_offset(0), m_shift(0), m_isTableOutdated(1), m_horizon(0), m_depth(0x40000)
{
}
