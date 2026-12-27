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

enum { MaximumStreets = 20, NoStreet = 0xffff };

static inline int isDirection(int restriction, int direction)
{
    return restriction == direction;
}

static inline int isRestricted(int restriction, const CGManeuverStreet &street, int node)
{
    return (isDirection(restriction, 1) && street.m_lastNode == node)
        || (isDirection(restriction, 2) && street.m_firstNode == node);
}

unsigned short CGManeuverTile::restrictedStreet(unsigned short street, int *direction) const
{
    if (m_streets) {
        int node = *direction ? m_streets[street].m_firstNode : m_streets[street].m_lastNode;
        if (isRestricted(m_streets[street].m_restriction, m_streets[street], node))
            return street;
        unsigned short start = street;
        street = (unsigned short)nextStreet(street, direction);
        if (street != start) {
            for (int i = MaximumStreets - 1; i >= 0; i--) {
                if (isRestricted(m_streets[street].m_restriction, m_streets[street], node))
                    return street;
                street = (unsigned short)nextStreet(street, direction);
                if (street == start)
                    break;
            }
        }
    }
    return NoStreet;
}

unsigned char CGManeuverTile::restrictionAmount(unsigned street, int direction, int node) const
{
    int amount = 0;
    unsigned start = street;
    if (m_streets) {
        if (isRestricted(m_streets[street].m_restriction, m_streets[street], node))
            amount++;
        street = (unsigned short)nextStreet(street, &direction);
        if (street != start) {
            for (int i = MaximumStreets - 1; i >= 0; i--) {
                if (isRestricted(m_streets[street].m_restriction, m_streets[street], node))
                    amount++;
                street = (unsigned short)nextStreet(street, &direction);
                if (street == start)
                    break;
            }
        }
    }
    return amount;
}
