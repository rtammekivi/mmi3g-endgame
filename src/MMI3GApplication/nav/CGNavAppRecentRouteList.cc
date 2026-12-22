/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CGNavAppRecentRoutesSM=0x0984df4c _ZN12CNavLocationD1Ev=0x080ff20c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavAppRecentRoutesSM.h"
#include "CHBList.h"

extern const char countrySeparator[] __asm__("s_0984e0c4");
extern const char spaceText[] __asm__("s_0984e0c8");
extern const char townSeparator[] __asm__("s_0984e0cc");
extern const char emptyRouteText[] __asm__("s_0984e0d0");

CNavRoute &CGNavAppRecentRouteList::at(int index)
{
    if (hbListCheckIndex(this, index, 851))
        return m_items[index];
    return m_default;
}

void CGNavAppRecentRouteList::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    for (int i = last + 1, j = first; i < m_count; j++, i++)
        m_items[j] = m_items[i];
    m_count += first - last - 1;
}

CHBString createRouteName(const CNavRoute &route)
{
    if (route.size() > 0) {
        CNavLocation location = route.getDetails(0).getDisplayLocation().withoutPercent();
        CHBString street;
        CHBString town;
        CHBString country;
        CHBString value;
        if (location.getCountryAbbreviation(value))
            country = value + CHBString(countrySeparator);
        if (location.getStreet(value)) {
            street = value;
            if (location.getHouseNumber(value))
                street.append(CHBString(spaceText) + value);
            if (location.getHouseNumberRange(value))
                street.append(CHBString(spaceText) + value);
        }
        if (location.getCrossing(value))
            street = value;
        if (location.getTown(value)) {
            town = value;
            if (location.getPostalCode(value))
                town = value + CHBString(spaceText) + town;
        } else if (location.getPostalCode(value)) {
            town = value;
        }
        if (street.length() != 0 && town.length() != 0)
            return country + street + CHBString(townSeparator) + town;
        if (street.isEmpty())
            return country + town;
        return country + street;
    }
    return CHBString(emptyRouteText);
}
