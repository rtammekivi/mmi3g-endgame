/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGDrawJob.h"

int CGDrawJob::splitRoute(const CGDrawTilePointer &tile, int index, const CGDrawRouteRange &range,
                          CGDrawRouteRange &current, CGDrawRouteRangeList &ranges) const
{
    int splitElement;
    int splitPoint;
    int relation = findSplitPoint(tile, index, &splitElement, &splitPoint);
    if (relation == -1)
        return 1;
    if (relation == 1)
        return 0;
    if (splitElement < range.m_first.m_element ||
        (splitElement == range.m_first.m_element && splitPoint < range.m_first.m_point))
        return 1;
    if (splitElement > range.m_last.m_element ||
        (splitElement == range.m_last.m_element && splitPoint > range.m_last.m_point))
        return 0;
    int element = splitElement;
    int point = splitPoint;
    while (point <= 0 && element > current.m_first.m_element) {
        element--;
        point = (unsigned short)tile->m_data->pointCount(element) - 1;
    }
    if (element > current.m_first.m_element || point > current.m_first.m_point || current.m_begin.m_0 ||
        current.m_begin.m_4) {
        current.m_last.m_element = element;
        current.m_last.m_point = point;
        current.m_end.clear();
        ranges.append(current);
    }
    current.m_first.m_element = splitElement;
    current.m_first.m_point = splitPoint;
    current.m_begin.clear();
    return 1;
}
