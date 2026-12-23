/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGManeuverTile.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLaneAmount __asm__("d_09d0f394");
extern const char s_wrongLanes[] __asm__("s_0983aa28");

unsigned CGManeuverTile::laneAmount(int street, int direction) const
{
    CHBTrace trace(&traceLaneAmount);
    unsigned char amount = 0;
    if (m_streets && street < m_streetAmount) {
        amount = m_streets[street].m_streetType;
        const unsigned short firstLane = m_streets[street].m_firstLane;
        if (this->lane(firstLane)) {
            unsigned char i = 0;
            amount = 0;
            const CGIZIndex *lane = this->lane(firstLane);
            while (lane && i < m_streets[street].m_streetType) {
                if (lane->isUsable(direction))
                    amount++;
                i++;
                lane = laneAt(street, i);
            }
        }
        const int isWrong = m_streets[street].m_streetType && !amount;
        if (isWrong) {
            amount = m_streets[street].m_streetType;
            trace.error(s_wrongLanes);
        }
    }
    return amount;
}
