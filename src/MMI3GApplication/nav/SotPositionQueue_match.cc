/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotPositionQueue.h"

struct SSegmentEnds {
    SNavPoint m_first;
    int m_12;
    SNavPoint m_last;
    int m_28[7];
    int m_length;
    int m_60[2];
};

int readSegmentEnds(int segment, char isReverse, SSegmentEnds *ends) __asm__("FUN_082731d4");
void interpolatePoint(const SNavPoint *from, const SNavPoint *to, int whole, int part, SNavPoint *result)
    __asm__("FUN_0827c844");

int SotPositionQueue::isMatched(const SMapMatches *const matches) const
{
    int isRoad = (matches->m_matches[0].m_kind == 1) | (matches->m_matches[0].m_kind == 3);
    if (isRoad) {
        if (matches->m_matches[0].m_segment)
            return 1;
    }
    return 0;
}

int SotPositionQueue::matchedPoint(const SMapMatches *matches, int index, SNavPoint *point, int *segment) const
{
    SSegmentEnds ends;
    if (index < 0 || index >= matches->m_count)
        return 0;
    int isUnmatched = (matches->m_matches[index].m_kind != 1) & (matches->m_matches[index].m_kind != 3);
    if (isUnmatched)
        return 0;
    if (readSegmentEnds(matches->m_matches[index].m_segment, matches->m_matches[index].m_direction, &ends))
        return 0;
    *segment = matches->m_matches[index].m_segment | (matches->m_matches[index].m_direction == 1);
    interpolatePoint(&ends.m_first, &ends.m_last, ends.m_length, matches->m_matches[index].m_length, point);
    return 1;
}
