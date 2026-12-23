/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

const CGManeuverSymbol *CGManeuverTile::symbol(unsigned short maneuver) const
{
    unsigned char i = 0;
    unsigned index = 0;
    for (; i < ManeuverAmount; i++) {
        if ((unsigned char)m_symbols[i].m_24 == (unsigned char)maneuver) {
            index = i;
            break;
        }
    }
    return &m_symbols[index];
}
