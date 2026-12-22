/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11SotPositionC2Ev=0x08f3e310 _ZN11SotWayPointC1Ev=0x08f35a2c _ZTV11SotWayPoint=0x09924720 */
#include "SotWayPoint.h"

SotWayPoint::SotWayPoint() : m_wayLength(0), m_direction(0), m_speed(0), m_flags(0)
{
}

void SotWayPoint::reset()
{
    clear();
    m_direction = m_speed = m_flags = 0;
    m_wayLength = 0;
}

void SotWayPointBuffer::init(SotWayPoint *points, unsigned int size)
{
    m_points = points;
    m_capacity = size / sizeof(SotWayPoint);
    m_count = 0;
    m_first = 0;
}
