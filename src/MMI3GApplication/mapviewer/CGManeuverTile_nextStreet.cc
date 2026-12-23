/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_0983a58c");

int CGManeuverTile::nextStreet(int street, int *direction) const
{
    if (street >= m_streetAmount)
        hbAssertFailed(1789, s_file);
    int next = -1;
    if (m_streets && street < m_streetAmount) {
        int nextDirection;
        if (*direction)
            nextDirection = !m_streets[street].m_directionAtFirst;
        else
            nextDirection = !m_streets[street].m_directionAtLast;
        if (*direction)
            street = m_streets[street].m_nextAtFirst;
        else
            street = m_streets[street].m_nextAtLast;
        *direction = nextDirection;
        next = street;
    }
    return next;
}
