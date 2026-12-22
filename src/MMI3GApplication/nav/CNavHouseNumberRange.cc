/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNavAppLISM.h"

int CNavHouseNumberRange::operator==(const CNavHouseNumberRange &other) const
{
    int result = 0;
    if (m_min == other.m_min && m_max == other.m_max)
        result = 1;
    return result;
}
