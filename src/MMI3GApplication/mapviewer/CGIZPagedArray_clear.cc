/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c */
#include "CGIZPagedArray.h"

void CGIZPagedArray::clear()
{
    if (m_pages) {
        for (int i = (m_size + PageSize - 1) / PageSize - 1; i >= 0; i--)
            delete m_pages[i];
        delete[] m_pages;
        m_pages = 0;
        m_size = 0;
    }
}
