/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRouteSegment.h"

int CRouteSegment::isEmpty() const
{
    int result = 0;
    if (!m_target && !m_index && m_8 == -1 && m_12 == -1 && !m_trailState && !m_type && !m_alternative)
        result = 1;
    return result;
}

int CRouteSegment::index() const
{
    if (hasIndex())
        return m_index;
    return -1;
}

int CRouteSegment::trailId() const
{
    if (m_type == SEGMENT_TRAIL)
        return (unsigned short)m_index;
    return 0;
}
