/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CManeuverWayC1Ev=0x08227294 _ZN13CManeuverTextC1Ev=0x082202fc _ZN13CManeuverTurnC1Ev=0x08213d3c _ZN13CManeuverWaysC1Ev=0x0820e580 _ZN14CManeuverPointC1Ev=0x0820827c _ZN14CManeuverRoadsC1Ev=0x08209a08 _ZN14CManeuverSignsC1Ev=0x08229710 _ZN9CManeuverC1ERK13CManeuverTurn=0x082227f8 _ZN9CManeuverC2ERK13CManeuverTurn=0x082228d4 _ZTV9CManeuver=0x09422b08 memcpy=0x08049910 */
#pragma interface
#include "CManeuver.h"

CManeuver::CManeuver(const CManeuverTurn &turn)
    : m_flags(0), m_turn(0), m_direction(0), m_exit(0), m_distance(0), m_type(0), m_side(0), m_roundabout(0),
      m_lane(0), m_sign(0), m_warning(0), m_length(0), m_time(0)
{
    reset(turn);
}

void CManeuver::reset(const CManeuverTurn &turn)
{
    m_info = turn;
    m_flags = 0;
    m_direction = -1;
    m_turn = 0;
    m_exit = -1;
    m_way.clear();
    m_nextWay.clear();
    m_distance = 0x3ffff;
    for (unsigned int i = 0; i < m_ways.getCount(); i++)
        m_ways.getWay(i)->clear();
    m_type = 0;
    m_side = -1;
    m_roundabout = -1;
    m_lane = 0;
    m_sign = 0;
    m_warning = 0;
    m_roads.clear();
    m_signs.clear();
    m_point.clear();
    m_length = 0;
    m_text.clear();
    clearLinks();
}
