/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardD1Ev=0x08338b08 */
#include "CGNavRTX.h"

CNavRoadSegment CNavRoadCursor::next()
{
    if (m_index < m_segments->count() - 1)
        m_index++;
    return m_segments->at(m_index);
}

CNavRoadSegment CNavRoadCursor::seek(int index)
{
    if (index >= 0 && index < m_segments->count())
        m_index = index;
    return m_segments->at(m_index);
}

CNavRoadSegment CNavRoadCursor::previous()
{
    if (m_index > 0)
        m_index--;
    return m_segments->at(m_index);
}

CNavSegmentCard CNavWayCursor::at(int index) const
{
    return m_segments->at(index);
}

CNavSegmentCard CNavWayCursor::seek(int index)
{
    if (index >= 0 && index < m_segments->count())
        m_index = index;
    return m_segments->at(m_index);
}

CNavSegmentCard CNavWayCursor::previous()
{
    if (m_index > 0)
        m_index--;
    return m_segments->at(m_index);
}

CNavSegmentCard CNavWayCursor::next()
{
    if (m_index < m_segments->count() - 1)
        m_index++;
    return m_segments->at(m_index);
}

SNavSegmentPosition CNavRoadCursor::position() const
{
    return m_segments->positionAt(m_index);
}

CNavRoadSegmentId CNavRoadCursor::segmentId() const
{
    CNavRoadSegmentId id;
    SNavSegmentPosition position = m_segments->positionAt(m_index);
    id.set(position.m_tile, position.m_segment, position.m_level, position.m_offset);
    return id;
}

CNavSegmentCard &CNavSegmentCard::operator=(const CNavSegmentCard &other)
{
    if (&other != this) {
        m_range = other.m_range;
        m_isToll = other.m_isToll;
        m_firstIndex = other.m_firstIndex;
        m_lastIndex = other.m_lastIndex;
        m_length = other.m_length;
        m_type = other.m_type;
    }
    return *this;
}
