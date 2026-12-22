/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CRouteDistanceC1Ev=0x081cfc56 _ZN17CManeuverDistanceC1Ev=0x081cfdb2 */
#include "CNavDeviceRouteGuidanceCtrl.h"

CRouteDistance::CRouteDistance() : m_distance(0), m_deviation(0), m_time(0), m_valid(0)
{
}

CRouteDistanceEx &CRouteDistanceEx::operator=(const CRouteDistanceEx &other)
{
    if (&other != this) {
        m_distance = other.m_distance;
        m_deviation = other.m_deviation;
        m_time = other.m_time;
        m_valid = other.m_valid;
    }
    return *this;
}

CManeuverDistance::CManeuverDistance() : m_distance(0), m_length(0), m_time(0), m_bearing(0)
{
}

CLaneGuidance &CLaneGuidance::operator=(const CLaneGuidance &other)
{
    if (&other != this) {
        m_state = other.m_state;
        m_count = other.m_count;
        m_arrows = other.m_arrows;
    }
    return *this;
}

CManeuver &CManeuver::operator=(const CManeuver &other)
{
    m_id = other.m_id;
    m_type = other.m_type;
    m_point = other.m_point;
    m_direction = other.m_direction;
    m_exit = other.m_exit;
    m_street = other.m_street;
    return *this;
}
