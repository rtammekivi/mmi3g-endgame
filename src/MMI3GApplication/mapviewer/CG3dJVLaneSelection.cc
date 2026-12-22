/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGManeuverTile.h"

int CG3dJVLaneSelection::find(const CGManeuverTile *tile, int street)
{
    m_isSet = 0;
    if (street >= 0 && street < tile->m_streetAmount) {
        for (; street < tile->m_streetAmount && tile->isRamp(street); street++) {
            int direction = tile->street(street).isLink() ^ 1;
            if (tile->connectionAmount(street, direction, 0, 0) == 2) {
                m_street = street;
                m_next = tile->nextStreet(street, &direction);
                const int nextDirection = direction;
                m_side = tile->nextStreet(m_next, &direction);
                int sideDirection = direction;
                if (tile->isRamp(m_side)) {
                    const int side = m_side;
                    m_side = m_next;
                    m_next = side;
                    sideDirection = nextDirection;
                }
                if (tile->laneAmount(m_side, sideDirection)) {
                    m_sideType = tile->streetType(m_side);
                    m_nextType = tile->streetType(m_next);
                    m_streetType = tile->streetType(m_street);
                    m_isSet = 1;
                    break;
                }
            }
        }
    }
    return m_isSet;
}
