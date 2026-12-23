/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CG3DRendererD1Ev=0x092f4688 _ZN12CG3DRendererD0Ev=0x092f47e8 _ZTV12CG3DRenderer=0x09a0a3d8 _ZN19CGGlobeRendererBaseD2Ev=0x0931c0d0 _ZN15CGGlobeListenerD2Ev=0x093c54f8 _ZN15CGGlobeSurfacesD1Ev=0x092b2430 _ZN14CG3DTextureIdsD1Ev=0x0804d504 _ZN12CG3DTileListD1Ev=0x092f4600 _ZN13CGGlobeCameraD1Ev=0x09334d18 _ZN16CG3DVertexCountsD1Ev=0x08111b1c _ZN15CGGlobeTileListD1Ev=0x08d33c3c _ZN19CGGlobeBufferedRectD1Ev=0x093c76e4 _ZN11SG3DHeightsD1Ev=0x093526a4 _ZN13CG3DModelViewD1Ev=0x093210ac _ZN11CGSyncMutexD1Ev=0x08081b8c _ZThn824_N12CG3DRendererD1Ev=0x092f4678 _ZThn824_N12CG3DRendererD0Ev=0x092f47d8 _ZdlPv=0x0807e414 */
#include "CG3DRenderer.h"

CG3DRenderer::~CG3DRenderer()
{
    m_projection = 0;
    m_styles = 0;
    if (m_meshSource)
        operator delete(m_meshSource);
}
