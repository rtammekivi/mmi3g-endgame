/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavLocationD2Ev=0x080ff20c _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN17CGSNavGeoLocationC1ERK12CNavLocation=0x08dbb8e8 _ZN17CNavLocationEntryD2Ev=0x08340920 _ZN18CGSNavLocationTextC1EiRK9CHBString=0x083408ec _ZN19CGSNavStateLocationC1ERK12CNavLocation=0x08dbb924 _ZN21CGSNavLocationEntriesC1ERK21CNavLocationEntryList=0x08343100 _ZN22CGSNavTownPartLocationC1ERK12CNavLocation=0x08dc4ff4 _ZN24CGSNavStreetPartLocationC1ERK12CNavLocation=0x08dc506c _ZN24CGSNavTownFilterLocationC1ERK12CNavLocation=0x08dc52ec _ZN26CGSNavCrossingPartLocationC1ERK12CNavLocation=0x08dc50a8 _ZN26CGSNavStreetFilterLocationC1ERK12CNavLocation=0x08dc5328 _ZN29CGSNavHouseNumberPartLocationC1ERK12CNavLocation=0x08dc5030 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavLIFilter.h"

extern const CHBTraceInfo filterTraceInfo __asm__("d_09d0fa48");
extern const CHBTraceInfo traceInfo __asm__("d_09d0fa54");
extern const char resultFormat[] __asm__("s_09851164");
extern const char radiusFormat[] __asm__("s_09851188");
extern const char textFormat[] __asm__("s_0985119c");
extern const char defaultLimitText[] __asm__("s_098511a0");
extern const char limitFormat[] __asm__("s_098511a8");

void CGSNavLIFilter::filter(const CNavLocation *location, int criterion)
{
    CHBTrace trace(&filterTraceInfo);
    if (!location) {
        m_result.clear();
        m_filtered.set(&m_result);
        return;
    }
    switch (criterion) {
    case 271:
        m_result.clear();
        break;
    case 1: {
        CGSNavTownPartLocation part(*location);
        m_result = CGSNavDescription(part);
        break;
    }
    case 16: {
        CGSNavHouseNumberPartLocation part(*location);
        m_result = CGSNavDescription(part);
        break;
    }
    case 4: {
        CGSNavStreetPartLocation part(*location);
        m_result = CGSNavDescription(part);
        break;
    }
    case NAV_LD_CROSSING: {
        CGSNavCrossingPartLocation part(*location);
        m_result = CGSNavDescription(part);
        break;
    }
    default:
        m_result = *location;
        if (m_observer)
            m_observer->onLocationFiltered(m_result, criterion);
        break;
    }
    trace.info(resultFormat, m_result.toString().c_str());
    m_filtered.set(&m_result);
}

void CGSNavLIFilter::remove(int criterion)
{
    CHBTrace trace(&traceInfo);
    m_isLocationSet.set(1);
    switch (criterion) {
    case NAV_LD_TOWN: {
        CGSNavTownFilterLocation location(*m_location.location());
        m_isLocationSet.set(0);
        *m_location.location() = location;
        break;
    }
    case NAV_LD_STREET: {
        CGSNavStreetFilterLocation location(*m_location.location());
        m_isLocationSet.set(0);
        *m_location.location() = location;
        break;
    }
    case 271: {
        CGSNavStateLocation location(*m_location.location());
        m_isLocationSet.set(0);
        *m_location.location() = location;
        break;
    }
    case 8:
        m_isLocationSet.set(0);
        m_location.location()->clear();
        break;
    }
}

void CGSNavLIFilter::build(const CGSNavCriterionList &criteria, const CHBString &radius, const CHBString &limit, CNavLocation &result)
{
    CHBTrace trace(&traceInfo);
    m_isLocationSet.set(1);
    for (int i = 0; i < criteria.count(); i++) {
        int criterion = criteria.at(i);
        switch (criterion) {
        case NAV_LD_POI_GEO_POS: {
            CGSNavGeoLocation location(*m_location.location());
            CNavGeoPos position;
            CGSNavPoiPositionInserter inserter;
            if (location.get(NAV_LD_GEO_POS, position))
                inserter.insert(result, position);
            else if (location.get(criterion, position))
                inserter.insert(result, position);
            CGSNavRadiusInserter().insert(result, radius);
            CGSNavLimitInserter().insert(result, limit);
            break;
        }
        case NAV_LD_GEO_POS: {
            CGSNavGeoLocation location(*m_location.location());
            CNavGeoPos position;
            location.get(NAV_LD_GEO_POS, position);
            CGSNavPositionInserter().insert(result, position);
            CGSNavRadiusInserter().insert(result, radius);
            CGSNavLimitInserter().insert(result, limit);
            break;
        }
        case NAV_LD_TOWN:
            result.append(CGSNavTownFilterLocation(*m_location.location()));
            break;
        case NAV_LD_STREET:
            result.append(CGSNavStreetFilterLocation(*m_location.location()));
            break;
        case 1:
        case 271:
            result.append(CGSNavStateLocation(*m_location.location()));
            break;
        }
    }
    m_isLocationSet.set(0);
    *m_location.location() = result;
}

int CGSNavLIFilter::setRadius(const CHBString &radius)
{
    CHBTrace trace(&traceInfo);
    if (radius.length() == 0)
        return 1;
    CHBString text(radius);
    trace.info(radiusFormat, text.c_str());
    m_isLocationSet.set(1);
    CGSNavGeoLocation location(*m_location.location());
    m_isLocationSet.set(0);
    if (location.size() <= 0)
        return 0;
    m_location.location()->clear();
    *m_location.location() = CGSNavDescription(location);
    CGSNavLocationText entry(NAV_LD_RADIUS, text);
    CGSNavLocationEntries entries(m_location.location()->entries());
    m_location.location()->clear();
    int count = 0;
    if (entries.at(0).getCriterion() == 198) {
        const CNavLocationEntry &limit = entries.at(0);
        m_location.location()->set(limit);
        count = 1;
    }
    m_location.location()->set(entry);
    for (int i = count; i < entries.count(); i++) {
        const CNavLocationEntry &other = entries.at(i);
        m_location.location()->set(other);
    }
    trace.info(textFormat, m_location.location()->toString().c_str());
    return 1;
}

int CGSNavLIFilter::setLimit(const CHBString &limit)
{
    CHBTrace trace(&traceInfo);
    if (limit.length() == 0)
        return 1;
    m_isLocationSet.set(1);
    CGSNavLocationEntries entries(m_location.location()->entries());
    m_isLocationSet.set(0);
    m_location.location()->clear();
    CHBString text(limit);
    if (text.length() == 0)
        text = defaultLimitText;
    trace.info(limitFormat, text.c_str());
    CGSNavLocationText entry(198, text);
    m_location.location()->set(entry);
    for (int i = 0; i < entries.count(); i++) {
        const CNavLocationEntry &other = entries.at(i);
        m_location.location()->set(other);
    }
    trace.info(textFormat, m_location.location()->toString().c_str());
    return 1;
}

void CGSNavLIFilter::set(const int &criterion, const CHBString &value)
{
    CHBTrace trace(&traceInfo);
    int id = criterion;
    switch (id) {
    case NAV_LD_POI_GEO_POS: {
        m_isLocationSet.set(1);
        CGSNavGeoLocation location(*m_location.location());
        CNavGeoPos position;
        location.get(NAV_LD_GEO_POS, position);
        m_isLocationSet.set(0);
        m_location.location()->clear();
        m_location.location()->set(id, position);
        break;
    }
    case NAV_LD_GEO_POS:
        setRadius(value);
        break;
    case 198:
        setLimit(value);
        break;
    default:
        remove(criterion);
        break;
    }
}
