/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN13CGdbRefFinderC1ERK17TGdbRefFinderLinesP11CGdbLineRefiP4CGdbP16CGdbLineRefCache=0x08cb6540 */
#include "CGdbRefFinder.h"

CGdbRefFinder::CGdbRefFinder(const TGdbRefFinderLine &line, short level, CGdbLineRef *references, int maximumReferences,
                             CGdb *gdb, CGdbLineRefCache *cache)
    : m_line(line), m_level(level), m_references(references), m_maximumReferences(maximumReferences), m_gdb(gdb),
      m_cache(cache)
{
}
