/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CG3DFrustumC1Ev=0x092fa6bc _ZN12CG3DTileListC1Ev=0x092f463c */
#include "CG3DRenderer.h"

void CG3DFrustum::setScale(const SG3DVertex &scale)
{
    m_scale = scale;
}

CG3DFrustum::CG3DFrustum() : m_width(0), m_height(0), m_origin(0, 0, 0, 1), m_scale(1, 1, 1, 1)
{
}

CG3DTileList::CG3DTileList()
{
}
