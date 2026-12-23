/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

enum { MAX_STREETS = 20, TOO_MANY_STREETS = 255, NO_OFFSET = 0x100 };

static inline int isLeaving(int offset)
{
    return offset < 0 || offset == NO_OFFSET;
}

static inline int isSet(int flag)
{
    return flag;
}

unsigned char CGManeuverTile::connectionAmount(int street, int direction, CGManeuverConnections *connections, int isStrict) const
{
    int amount = 0;
    int i = MAX_STREETS;
    if (m_streets && (unsigned)street < (unsigned)m_streetAmount) {
        const int start = street;
        unsigned char oneWays = 0;
        oneWays += m_streets[street].isOneWay() ? 1 : 0;
        if (connections) {
            for (int k = 6; k >= 0; k--)
                connections->m_amounts[k] = 0;
            if (!isStrict || m_streets[street].m_isUsable)
                connections->m_amounts[m_streets[street].m_type]++;
            if (!m_streets[street].m_isUsable)
                connections->m_20++;
        }
        street = nextStreet(street, &direction);
        while (street != start && --i > 0) {
            if (connections && !m_streets[street].m_isUsable)
                connections->m_20++;
            int isEntering;
            if (direction)
                isEntering = m_streets[street].m_1c > 0;
            else
                isEntering = isLeaving(m_streets[street].m_1c);
            if (!isStrict || (m_streets[street].m_isUsable && isSet(isEntering))) {
                if (connections)
                    connections->m_amounts[m_streets[street].m_type]++;
                oneWays += m_streets[street].isOneWay() ? 1 : 0;
                amount++;
            }
            street = nextStreet(street, &direction);
        }
        if (connections)
            connections->m_amount = oneWays;
        if (i <= 0)
            return TOO_MANY_STREETS;
    }
    return amount;
}
