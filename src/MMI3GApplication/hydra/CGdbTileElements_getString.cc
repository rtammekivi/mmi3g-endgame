/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb */
#include "CGdbTileElements.h"

const char *CGdbTileElements::getString(unsigned index) const
{
    const char *base = reinterpret_cast<const char *>(this);
    const char *strings = m_104[0] ? base + m_104[0] : 0;
    const int *indices = m_104[1] ? reinterpret_cast<const int *>(base + m_104[1]) : 0;
    if (((strings != 0) & (indices != 0)) != 0) {
        if (index >= 0x3ff40000)
            return strings + static_cast<unsigned short>(indices[index + 0xc0000]);
    }
    return 0;
}
