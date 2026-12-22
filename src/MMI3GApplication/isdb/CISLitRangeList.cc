/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CISLitText.h"

static inline int isGreater(int first, int second) { return first > second; }

int CISLitRange::cut(int *start, unsigned short *length) const
{
    int size = *length;
    int first = *start;
    int last = first + size;
    int end = m_length + m_start;
    if (!isGreater(last, m_start) || first >= end)
        return 0;
    int isAfterStart = first >= m_start;
    int isBeforeEnd = end >= last;
    if (isAfterStart & isBeforeEnd)
        return 1;
    int isBeforeStart = m_start > first;
    if (isBeforeStart & isBeforeEnd) {
        *length = m_start - first;
        return 0;
    }
    int isAfterEnd = last > end;
    if (isAfterStart & isAfterEnd) {
        *start = end;
        *length = last - end;
        return 0;
    }
    return 0;
}

int addLitRange(int start, unsigned short length, unsigned type, int *amount, int maximum, CISLitTypedRange *ranges)
{
    for (int i = 0; i < *amount; i++) {
        if (ranges[i].m_type == type && ranges[i].extend(start, length))
            return 1;
        if (ranges[i].m_type < type && ranges[i].cut(&start, &length))
            return 1;
    }
    if (*amount >= maximum)
        return 0;
    ranges[*amount].m_start = start;
    ranges[*amount].m_length = length;
    ranges[*amount].m_index = 0;
    ranges[*amount].m_type = type;
    (*amount)++;
    return 1;
}
