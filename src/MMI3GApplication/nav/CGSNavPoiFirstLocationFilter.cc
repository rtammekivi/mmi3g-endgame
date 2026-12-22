/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CNavLocationD2Ev=0x080ff20c _ZN12CNavLocationD1Ev=0x080ff20c _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN17CGSNavGeoLocationC1ERK12CNavLocation=0x08dbb8e8 _ZN19CGSNavStateLocationC1ERK12CNavLocation=0x08dbb924 _ZN19CGSNavPlaceLocationC1ERK12CNavLocation=0x08dbb8ac _ZN22CGSNavVicinityLocationC1ERK12CNavLocation=0x08dbcfbc _ZN26CGSNavTownFirstHouseNumberC1ERK12CNavLocation=0x08dbb7a4 */
#include "CGSNavLocationFilters.h"
#include "CGSNavValueFilters.h"

class CGSNavPlaceLocation : public CNavLocation {
public:
    CGSNavPlaceLocation(const CNavLocation &location);
};

class CGSNavVicinityLocation : public CNavLocation {
public:
    CGSNavVicinityLocation(const CNavLocation &location);
};

class CGSNavPoiFirstLocationFilter {
public:
    void filter(CNavLocation *location, int criterion) __asm__("FUN_08dbcff8");
};

void CGSNavPoiFirstLocationFilter::filter(CNavLocation *location, int criterion)
{
    if (!location)
        return;
    switch (criterion) {
    case 2: {
        CGSNavPlaceLocation filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    case 3: {
        CGSNavGeoLocation position(*location);
        CGSNavVicinityLocation vicinity((CGSNavDescription(position)));
        CGSNavStateLocation state(*location);
        *location = CGSNavDescription(vicinity);
        location->append(CGSNavDescription(state));
        break;
    }
    case 6: {
        CGSNavTownFirstHouseNumber filtered(*location);
        *location = CGSNavDescription(filtered);
        break;
    }
    }
}
