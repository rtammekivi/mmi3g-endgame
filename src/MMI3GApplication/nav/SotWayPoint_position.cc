/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotWayPointTracer.h"

SotWayPoint &SotWayPoint::operator=(const SNavPosition &position)
{
    setLongitude(position.m_longitude);
    setLatitude(position.m_latitude);
    m_time = position.m_time;
    m_direction = 0;
    m_distance = 0;
    m_flags = 0;
    if (position.m_flags & 1)
        m_flags = 32;
    if (position.m_flags & 2)
        m_flags |= 64;
    return *this;
}

static inline int isInside(int index, int count)
{
    return count > 0 && index >= 0;
}

int SotWayPointList::setPosition(int index)
{
    if (isInside(index, m_count) && index < m_count) {
        m_position = index;
        return 1;
    }
    return 0;
}
