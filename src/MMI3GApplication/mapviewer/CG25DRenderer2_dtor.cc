/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CG25DRenderer2D1Ev=0x0930b350 _ZN14CG25DRenderer2D0Ev=0x0930b268 _ZTV14CG25DRenderer2=0x09a0bedc _ZN19CGGlobeRendererBaseD2Ev=0x0931c0d0 _ZN15CGGlobeSurfacesD1Ev=0x092b2430 _ZN13CGGlobeCameraD1Ev=0x09334d18 _ZN12CG2DGroupMapD1Ev=0x0930b250 _ZN14CG25DHighlightD1Ev=0x093267cc _ZN19CGGlobeBufferedRectD1Ev=0x093c76e4 _ZN15CG2DOverlayListD1Ev=0x09307b34 _ZN11CG2DOverlayD1Ev=0x09321a44 _ZdlPv=0x0807e414 */
#include "CG25DRenderer2.h"

CG25DRenderer2::~CG25DRenderer2()
{
    delete m_overlay;
    m_overlay = 0;
    operator delete(m_target.m_surface);
    m_target.m_surface = 0;
}
