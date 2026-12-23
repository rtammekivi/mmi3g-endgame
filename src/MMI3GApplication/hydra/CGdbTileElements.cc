/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: */
#include "CGdbTileElements.h"

extern const CGnTraceContext traceElement __asm__("d_099f3b88");
extern const char s_indexInRange[] __asm__("s_099f3470");
extern const char s_indexOutOfRange[] __asm__("s_099f348c");

const SGdbTileElement *CGdbTileElements::getElement(unsigned index) const
{
    GN_LIGHT_ASSERT(index < m_numberOfElements, &traceElement, GnError, 88, s_indexInRange, (s_indexOutOfRange));
    const char *elements = reinterpret_cast<const char *>(this) + m_elementOffset;
    return reinterpret_cast<const SGdbTileElement *>(elements) + index;
}

const SGdbTileIndexEntry *CGdbTileElements::getIndexEntry(unsigned index) const
{
    const char *entries = m_indexOffset ? reinterpret_cast<const char *>(this) + m_indexOffset : 0;
    if (entries && index < m_numberOfIndexEntries)
        return reinterpret_cast<const SGdbTileIndexEntry *>(entries) + index;
    return 0;
}
