/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int angleOf(int x, int y) __asm__("FUN_08cf965c");
extern const char s_file[] __asm__("s_0983a58c");

enum { NO_STREET = 0xffff, NO_ANGLE = 0xffff, MAX_STREETS = 20, KIND_MASK = 31 };

int CGManeuverTile::widestTurn(unsigned street, int *direction) const
{
    const unsigned start = street;
    int widest = NO_STREET;
    int widestDirection = *direction;
    if (street >= (unsigned)m_streetAmount)
        hbAssertFailed(1813, s_file);
    if (m_streets && street < (unsigned)m_streetAmount) {
        const CGManeuverNode &center = node(startNode(street, *direction));
        const CGManeuverNode &end = node(endNode(street, *direction));
        int startAngle = angleOf(end.m_x - center.m_x, end.m_y - center.m_y);
        unsigned widestAngle = 0;
        street = (unsigned short)nextStreet(street, direction);
        int i = MAX_STREETS;
        while (street != start && --i >= 0) {
            const CGManeuverNode &nextEnd = node(endNode(street, *direction));
            unsigned short angle = (angleOf(nextEnd.m_x - center.m_x, nextEnd.m_y - center.m_y) - startAngle + 360) % 360;
            if (angle > widestAngle) {
                widestAngle = angle;
                widest = street;
                widestDirection = *direction;
            }
            street = (unsigned short)nextStreet(street, direction);
        }
    }
    *direction = widestDirection;
    return widest;
}

int CGManeuverTile::narrowestTurn(unsigned street, int *direction) const
{
    const unsigned start = street;
    int narrowestDirection = *direction;
    int narrowest = NO_STREET;
    if (street >= (unsigned)m_streetAmount)
        hbAssertFailed(1850, s_file);
    if (m_streets && street < (unsigned)m_streetAmount) {
        const CGManeuverNode &center = node(startNode(street, *direction));
        const CGManeuverNode &end = node(endNode(street, *direction));
        int startAngle = angleOf(end.m_x - center.m_x, end.m_y - center.m_y);
        unsigned narrowestAngle = NO_ANGLE;
        street = (unsigned short)nextStreet(street, direction);
        int i = MAX_STREETS;
        while (street != start && --i >= 0) {
            const CGManeuverNode &nextEnd = node(endNode(street, *direction));
            unsigned short angle = (angleOf(nextEnd.m_x - center.m_x, nextEnd.m_y - center.m_y) - startAngle + 360) % 360;
            if (angle < narrowestAngle) {
                narrowestAngle = angle;
                narrowest = street;
                narrowestDirection = *direction;
            }
            street = (unsigned short)nextStreet(street, direction);
        }
    }
    *direction = narrowestDirection;
    return narrowest;
}

void CGManeuverTile::classifyNodes()
{
    if (!m_isClassified && m_nodes && m_streets) {
        for (unsigned i = 0; i < (unsigned)m_streetAmount; i++) {
            if (!(m_nodes[m_streets[i].m_firstNode].m_flags & KIND_MASK))
                classifyNode(i, 1);
            if (!(m_nodes[m_streets[i].m_lastNode].m_flags & KIND_MASK))
                classifyNode(i, 0);
        }
        m_isClassified = 1;
    }
}
