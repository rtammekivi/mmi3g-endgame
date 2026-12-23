/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGGlobeRendererD1Ev=0x092e05b4 _ZN15CGGlobeRendererD0Ev=0x092e06d0 _ZTV15CGGlobeRenderer=0x09a0925c _ZN19CGGlobeRendererBaseD2Ev=0x0931c0d0 _ZN15CGGlobeListenerD2Ev=0x093c54f8 _ZN15CGGlobeSurfacesD1Ev=0x092b2430 _ZN10CGGlobeIdsD1Ev=0x0804d504 _ZN13CGGlobeCameraD1Ev=0x09334d18 _ZN13CGGlobeLabelsD1Ev=0x08111b1c _ZN15CGGlobeTileListD1Ev=0x08d33c3c _ZN19CGGlobeBufferedRectD1Ev=0x093c76e4 _ZThn824_N15CGGlobeRendererD1Ev=0x092e05a4 _ZThn824_N15CGGlobeRendererD0Ev=0x092e06c0 _ZdlPv=0x0807e414 */
#include "CGGlobeRenderer.h"

CGGlobeRenderer::~CGGlobeRenderer()
{
    m_projection = 0;
    m_overlay = 0;
    if (m_vertices)
        operator delete(m_vertices);
    operator delete(m_indices);
}
