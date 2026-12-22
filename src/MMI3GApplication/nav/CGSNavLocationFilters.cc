/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavLocationFilters.h"

extern const char zeroText[] __asm__("s_09851148");

void CGSNavStateLocation::filter(CNavLocation &location)
{
    CHBString state;
    CHBString country;
    int i = 0;
    while (i < location.size()) {
        if (location.entry(i).getCriterion() == 1) {
            country = location.entry(i).getValue();
            i++;
        } else if (location.entry(i).getCriterion() == 271) {
            state = location.entry(i).getValue();
            i++;
        } else {
            location.removeAt(i);
        }
    }
    if (location.size() > 1) {
        if (country == state)
            location.remove(271);
        else
            location.remove(1);
    }
}

void CGSNavTownFilterLocation::filter(CNavLocation &location)
{
    int i = 0;
    while (i < location.size()) {
        if (location.entry(i).getCriterion() == 1 || location.entry(i).getCriterion() == 271
            || location.entry(i).getCriterion() == NAV_LD_TOWN || location.entry(i).getCriterion() == NAV_LD_DETAIL)
            i++;
        else
            location.removeAt(i);
    }
}

void CGSNavStreetFilterLocation::filter(CNavLocation &location)
{
    int i = 0;
    while (i < location.size()) {
        if (location.entry(i).getCriterion() == 1 || location.entry(i).getCriterion() == 271
            || location.entry(i).getCriterion() == NAV_LD_TOWN || location.entry(i).getCriterion() == NAV_LD_STREET
            || location.entry(i).getCriterion() == NAV_LD_DETAIL)
            i++;
        else
            location.removeAt(i);
    }
}

void CGSNavRegionLocation::filter(CNavLocation &location)
{
    CHBString state;
    CHBString country;
    int i = 0;
    while (i < location.size()) {
        if (location.entry(i).getCriterion() == 279) {
            i++;
        } else if (location.entry(i).getCriterion() == 1) {
            country = location.entry(i).getValue();
            i++;
        } else if (location.entry(i).getCriterion() == 271) {
            state = location.entry(i).getValue();
            i++;
        } else {
            location.removeAt(i);
        }
    }
    if (country == state)
        location.remove(271);
}

void CGSNavLimitInserter::insert(CNavLocation &location, const CHBString &limit)
{
    if (location.size() > 0 && limit != zeroText) {
        if (location.entry(0).getCriterion() == NAV_LD_RADIUS)
            location.insert(1, 198, limit);
        else
            location.insert(0, 198, limit);
    }
}
