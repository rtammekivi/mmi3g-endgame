/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "maneuverRecord.h"

int spokenDistance() __asm__("FUN_082a4758");
const SManeuverLane *currentLane(const SManeuverRecord *maneuver) __asm__("FUN_0821e948");
int splitPhase(int phase, int *first, int *second) __asm__("FUN_082afb00");

void fillAnnouncement(SAnnouncement *data, SManeuverRecord *maneuver)
{
    memset(data, 0, sizeof(*data));
    data->m_distance = spokenDistance();
    clearRecord((SSegmentRecord *)&data->m_record);
    if (maneuver->m_announcement == 20)
        maneuver->m_next.copyRecord((SSegmentRecord *)&data->m_record, 1);
    data->m_side = maneuver->m_side;
    data->m_street = maneuver->m_street;
    data->m_exitNumber = maneuver->m_exitNumber;
    data->m_direction = currentLane(maneuver)->m_direction;
    data->m_isRamp = maneuver->m_from.m_isRamp;
    data->m_road = maneuver->m_laneCount;
    data->m_numbering = maneuver->m_to.m_numbering;
    data->m_lane = maneuver->m_lane;
    splitPhase(maneuver->m_phase, &data->m_phase[0], &data->m_phase[1]);
    data->m_symbols = maneuver->m_symbols;
    data->m_hasSymbols = maneuver->m_hasSymbols != 0;
}
