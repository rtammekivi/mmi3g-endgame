/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CNavWayPointFilter.h"

struct SNavFilterValues {
    enum { MAXIMUM = 32 };

    int m_ids;
    int m_count;
    int m_values[MAXIMUM];
};

void readFilterValues(SNavFilterValues *values, const CNavWayPointFilter &filter) __asm__("FUN_08e594f4");

void readFilterValues(SNavFilterValues *values, const CNavWayPointFilter &filter)
{
    values->m_ids = filter.ids();
    int count = filter.count();
    if (count > SNavFilterValues::MAXIMUM)
        count = SNavFilterValues::MAXIMUM;
    int i;
    for (i = 0; i < count; i++)
        values->m_values[i] = filter.valueAt(i);
    for (i = count; i < SNavFilterValues::MAXIMUM; i++)
        values->m_values[i] = 0;
    values->m_count = count;
}
