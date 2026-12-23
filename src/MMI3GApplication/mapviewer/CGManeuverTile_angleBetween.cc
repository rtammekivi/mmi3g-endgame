/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int angleOf(int x, int y) __asm__("FUN_08cf965c");
extern const char s_file[] __asm__("s_0983a58c");

enum { NO_ANGLE = 0xffff };

inline void CGManeuverTile::updateAngle(unsigned street) const
{
    if (m_streets[street].m_angle == NO_ANGLE) {
        m_streets[street].m_angle = angleOf(node(m_streets[street].m_lastNode).m_x - node(m_streets[street].m_firstNode).m_x,
                                            node(m_streets[street].m_lastNode).m_y - node(m_streets[street].m_firstNode).m_y);
    }
}

short CGManeuverTile::angleBetween(unsigned street, int direction, unsigned nextStreet, int nextDirection) const
{
    short difference = 0;
    if (street >= (unsigned)m_streetAmount)
        hbAssertFailed(2549, s_file);
    if (nextStreet >= (unsigned)m_streetAmount)
        hbAssertFailed(2550, s_file);
    if (m_streets && street < (unsigned)m_streetAmount && nextStreet < (unsigned)m_streetAmount) {
        updateAngle(street);
        updateAngle(nextStreet);
        unsigned short angle = m_streets[street].m_angle;
        unsigned short nextAngle = m_streets[nextStreet].m_angle;
        if (!direction)
            angle = (angle + 180) % 360;
        if (!nextDirection)
            nextAngle = (nextAngle + 180) % 360;
        difference = nextAngle - angle;
    }
    return difference;
}
