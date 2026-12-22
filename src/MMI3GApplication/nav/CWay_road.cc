/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CWay.h"

long getWayDistance(const CWayData *way) __asm__("FUN_08ecd5c4");
int getCountryLevel(int country) __asm__("FUN_08ed05d0");
WayFlags getWayFlags(const CWayElement *element) __asm__("FUN_08ecd79c");

long CWay::getLength()
{
    CWayData way;
    getWay(&way);
    long length = getWayDistance(&way);
    long result = 0;
    if (length >= 0)
        result = length;
    return result;
}

bool CWay::isBlocked()
{
    WayFlags flags;
    const CWayElement *element = getElement();
    flags.m_blocked = 0;
    if (element)
        flags = getWayFlags(element);
    return flags.m_blocked;
}

bool CWay::isMinorRoad()
{
    int country = getCountry();
    if (country < 65 || country > 114)
        return false;
    return getCountryLevel(country) > 2;
}

bool CWay::isMainRoad()
{
    int country = getCountry();
    if (country < 65 || country > 114)
        return false;
    return getCountryLevel(country) == 2;
}

void CWay::update()
{
    CWayData way;
    if (getWay(&way))
        m_info.apply(this, &way);
}
