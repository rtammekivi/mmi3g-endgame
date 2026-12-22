/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#include "CGManeuverTile.h"

int CGManeuverSymbol::side() const
{
    int side = 0;
    const unsigned directions = m_directions;
    if (directions != 1) {
        const unsigned amount = m_amount;
        unsigned i;
        for (i = 0; i < amount; i++) {
            if (directions & (1 << i))
                break;
        }
        const int isUpper = i >= amount / 2;
        side = isUpper + 1;
    }
    return side;
}
