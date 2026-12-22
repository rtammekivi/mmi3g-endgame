/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CWayIterator.h"

void CWayIterator::skipSegment()
{
    if (!m_atEnd) {
        m_segment++;
        m_index++;
    }
}

static inline bool isSameWay(short first, short second)
{
    return second == first;
}

bool operator==(const CWayIterator &first, const CWayIterator &second)
{
    return (first.m_index == second.m_index && isSameWay(first.m_wayNumber, second.m_wayNumber)) ||
           (first.m_atEnd && second.m_atEnd);
}
