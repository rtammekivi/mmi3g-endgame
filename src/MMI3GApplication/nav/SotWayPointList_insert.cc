/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "SotWayPoint.h"

extern "C" void *memmove(void *target, const void *source, unsigned int size) __asm__("FUN_0804929c");
extern "C" void *memcpy(void *target, const void *source, unsigned int size) __asm__("FUN_08049910");

static inline int isUnusable(int index, int count, const SotWayPoint *point)
{
    return index >= count || !point;
}

int SotWayPointList::insert(int index, const SotWayPoint *point)
{
    if (!m_count || isUnusable(index, m_count, point) || m_count >= m_capacity)
        return 0;
    SotWayPoint *from = m_points + index;
    SotWayPoint *to = from + 1;
    if (!to)
        return 0;
    if (!from)
        return 0;
    memmove(to, from, (m_count - index) * sizeof(SotWayPoint));
    memcpy(from, point, sizeof(SotWayPoint));
    m_count++;
    return 1;
}
