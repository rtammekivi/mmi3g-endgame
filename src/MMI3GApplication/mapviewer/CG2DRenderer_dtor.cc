/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CG2DRendererD1Ev=0x093178fc _ZN12CG2DRendererD0Ev=0x09317814 _ZTV12CG2DRenderer=0x09a0cba0 _ZN19CGGlobeRendererBaseD2Ev=0x0931c0d0 _ZN15CGGlobeSurfacesD1Ev=0x092b2430 _ZN15CGGlobeTileListD1Ev=0x08d33c3c _ZN11CGSyncMutexD1Ev=0x08081b8c _ZN13CG2DTileCacheD1Ev=0x0930b250 _ZN19CGGlobeBufferedRectD1Ev=0x093c76e4 _ZN15CG2DOverlayListD1Ev=0x09307b34 _ZN10CG2DBufferD1Ev=0x093210ac _ZdlPv=0x0807e414 */
#include "CG2DRenderer.h"

CG2DRenderer::~CG2DRenderer()
{
    if (m_group) {
        delete m_group;
        m_group = 0;
    }
    m_styles = 0;
    m_tiles.m_projection = 0;
}
