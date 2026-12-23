/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG25DRenderer2.h"

void CG25DRenderer2::cleanupSurface()
{
    if (m_target.isValid())
        m_context.m_surface->release(*m_target.m_size);
}
