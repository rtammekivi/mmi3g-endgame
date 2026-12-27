/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

enum {
    SYMBOL_NONE = 0,
    SYMBOL_EXIT = 11,
    SYMBOL_JUNCTION = 13,
    SYMBOL_FORK_LEFT = 15,
    SYMBOL_FORK_RIGHT = 16,
    SYMBOL_FORK = 19,
    MAX_FORK_ANGLE = 39,
    MAX_EXIT_ANGLE = 4
};

static inline int isPlain(const CGManeuverConnections *connections, short angle)
{
    return !connections->m_amounts[5] && angle > 0;
}

static inline int isFork(short widestAngle, short narrowestAngle)
{
    return widestAngle <= MAX_FORK_ANGLE && narrowestAngle <= MAX_FORK_ANGLE;
}

int CGManeuverTile::forkSymbol(unsigned street, int direction, const CGManeuverConnections *connections) const
{
    int result = SYMBOL_NONE;
    if (m_streets) {
        int widestDirection = direction;
        int narrowestDirection = direction;
        const int widest = widestTurn(street, &widestDirection);
        const int narrowest = narrowestTurn(street, &narrowestDirection);
        short widestAngle = angleBetween(street, 1 ^ direction, widest, widestDirection);
        short narrowestAngle = angleBetween(street, 1 ^ direction, narrowest, narrowestDirection);
        if (widestAngle < 0)
            widestAngle = -widestAngle;
        if (narrowestAngle < 0)
            narrowestAngle = -narrowestAngle;
        if (connections && !connections->m_amounts[0] && isPlain(connections, widestAngle) && narrowestAngle > 0) {
            if (widestAngle < narrowestAngle
                && laneAmount(widest, widestDirection) > laneAmount(narrowest, narrowestDirection))
                result = SYMBOL_FORK_LEFT;
            else if (widestAngle > narrowestAngle
                     && laneAmount(widest, widestDirection) < laneAmount(narrowest, narrowestDirection))
                result = SYMBOL_FORK_RIGHT;
            else if (isFork(widestAngle, narrowestAngle))
                result = SYMBOL_FORK;
            else
                result = SYMBOL_JUNCTION;
        } else if (m_streets[(unsigned short)widest].type() == CGManeuverStreet::SlipRoad && m_streets[(unsigned short)narrowest].type() != CGManeuverStreet::SlipRoad) {
            if (m_streets[(unsigned short)narrowest].roadClass() == m_streets[(unsigned short)widest].roadClass())
                result = SYMBOL_FORK;
            else
                result = SYMBOL_FORK_RIGHT;
        } else if (m_streets[(unsigned short)narrowest].type() == CGManeuverStreet::SlipRoad && m_streets[(unsigned short)widest].type() != CGManeuverStreet::SlipRoad) {
            if (m_streets[(unsigned short)narrowest].roadClass() == m_streets[(unsigned short)widest].roadClass())
                result = SYMBOL_FORK;
            else
                result = SYMBOL_FORK_LEFT;
        } else if (widestAngle < narrowestAngle) {
            if (widestAngle <= MAX_EXIT_ANGLE) {
                result = SYMBOL_FORK_LEFT;
                if (widestAngle < MAX_EXIT_ANGLE && isRamp(street) && isRamp(widest))
                    result = SYMBOL_EXIT;
            }
        } else if (narrowestAngle <= MAX_EXIT_ANGLE) {
            result = SYMBOL_FORK_RIGHT;
            if (narrowestAngle < MAX_EXIT_ANGLE && isRamp(street) && isRamp(narrowest))
                result = SYMBOL_EXIT;
        }
    }
    return result;
}
