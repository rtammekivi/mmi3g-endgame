/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "CRGManeuverCalc.h"
#include "rgTrace.h"

struct SEntryLane {
    short m_angle;
    bool m_isRight;
    signed char m_position;
};

struct SEntryLanes {
    unsigned int count() const __asm__("FUN_0828f8c0");
    SEntryLane *at(unsigned int index) __asm__("FUN_0828ccec");
};

extern const char s_entryMoved[] __asm__("s_0945bed0");

static inline SEntryLanes *entryLanes(CRGManeuver *maneuver)
{
    return reinterpret_cast<SEntryLanes *>(&maneuver->m_turns);
}

void CRGManeuverCalc::setEntryLanes(const CRGJunction *junction, CRGManeuver *maneuver)
{
    int middle = 50;
    int lowest = 0;
    int highest = 100;
    if (m_hasZoom)
        return;
    if (m_zoomLinks)
        return;
    if (junction->m_isRoundabout && !junction->m_isSquare) {
        lowest = 35;
        highest = 65;
        if (junction->m_isSmall) {
            lowest = 40;
            highest = 60;
        }
    }
    signed char entry = maneuver->m_pos.m_shape.m_curvature;
    if (entry > highest || entry < lowest) {
        rgTrace(&traceInfo, s_entryMoved, entry, 50);
        for (unsigned int i = 0; i < entryLanes(maneuver)->count(); i++) {
            int position = entryLanes(maneuver)->at(i)->m_position;
            if (position < entry)
                entryLanes(maneuver)->at(i)->m_position = position * middle / entry;
            else
                entryLanes(maneuver)->at(i)->m_position = 100 - (100 - position) * 50 / (100 - entry);
        }
        maneuver->m_pos.m_shape.m_curvature = 50;
    }
}
