/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CNavLocationD2Ev=0x080ff20c _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN19CGSNavTownFirstTownC1ERK12CNavLocation=0x08dbb72c _ZN21CGSNavLocationEntriesC1ERK21CNavLocationEntryList=0x08343100 _ZN21CGSNavStreetFirstTownC1ERK12CNavLocation=0x08dbb5ac _ZN21CGSNavTownFirstStreetC1ERK12CNavLocation=0x08dbb768 _ZN23CGSNavStreetFirstStreetC1ERK12CNavLocation=0x08dbb5e8 _ZN26CGSNavTownFirstHouseNumberC1ERK12CNavLocation=0x08dbb7a4 _ZN28CGSNavStreetFirstHouseNumberC1ERK12CNavLocation=0x08dbb624 */
#include "CGSNavLIFilter.h"
#include "CGSNavValueFilters.h"

void CGSNavStreetFirstLocationFilter::filter(CNavLocation *location, int criterion)
{
    if (!location)
        return;
    switch (criterion) {
    case NAV_LD_TOWN: {
        CGSNavStreetFirstTown filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    case NAV_LD_STREET: {
        CGSNavStreetFirstStreet filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    case 6: {
        CGSNavStreetFirstHouseNumber filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    }
}

void CGSNavTownFirstLocationFilter::filter(CNavLocation *location, int criterion)
{
    if (!location)
        return;
    switch (criterion) {
    case NAV_LD_TOWN: {
        CGSNavTownFirstTown filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    case NAV_LD_STREET: {
        CGSNavTownFirstStreet filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    case 6: {
        CGSNavTownFirstHouseNumber filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    }
}

void CGSNavPoiPositionConverter::convert(CNavLocation &location)
{
    CGSNavLocationEntries entries(location.entries());
    entries.at(location.indexOf(NAV_LD_GEO_POS)).setCriterion(NAV_LD_POI_GEO_POS);
    location.clear();
    for (int i = 0; i < entries.count(); i++)
        location.set(entries.at(i));
}
