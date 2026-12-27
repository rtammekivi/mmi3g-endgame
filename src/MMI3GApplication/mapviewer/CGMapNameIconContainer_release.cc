/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-follow-jumps -fno-cse-skip-blocks -fno-gcse -fno-guess-branch-probability -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI18SGMapNameIconEntryEixEi=0x0929c214 */
#define MAPNAME_FILE "s_09a00a80"
#include "CGMapNameIconContainer.h"

template <> SGMapNameIconEntry &CHBList<SGMapNameIconEntry>::operator[](int index);

void CGMapNameIconContainer::release(CGMapNameDrawContext *context)
{
    if (!m_target.isFace()) {
        m_target.release(context);
    } else if (m_target.image() && m_style) {
        m_target.release(context);
        m_style->releaseTexture(context, container() != 0);
    }
    CHBList<SGMapNameIconEntry> *const entries = &m_entries;
    for (int i = 0; i < entries->count(); i++)
        if ((*entries)[i].m_icon)
            (*entries)[i].m_icon->release(context);
}
