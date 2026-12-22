/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CGNavDevRequests.h"
#include "CGNavDevUtil.h"

extern const char s_convertToTripDefinitionGuidableLocatnionIsEmptyDetailWithout[] __asm__("s_09847674");
extern const char s_convertToTripDefinitionGuidableLocationIsEmptyFallbackToNavi[] __asm__("s_098476e4");
extern const char s_convertToTripDefinitionNoNavIdAnywhereFallbackToLocation[] __asm__("s_09847744");
extern const char s_cGNavDevUtilCpp[] __asm__("s_098474a0");
extern const CHBTraceInfo traceBaseCGNavDevUtilConvert __asm__("d_09d0f74c");

const CNavTripDefinition &navTripDefinition(CNavTripDefinition &definition, const CNavRoute &route)
{
    CHBTrace trace(&traceBaseCGNavDevUtilConvert);
    for (int i = 0; i < route.size(); i++) {
        CNavRouteCriteria criteria;
        int count = 32;
        criteria = navRouteCriteria(criteria, count, route.at(i).m_option);
        CNavTripStation &station = definition.at(i);
        CNavTripStart start;
        CNavLocation location;
        CNavGeoPos position;
        CHBString navId;
        if (route.at(i).m_details.getDetails().size() > 0) {
            start = navTripStart(start, route.at(i).m_details.getDetails());
        } else if (route.at(i).getPosition().getText(NAV_LD_NAV_ID, navId)) {
            trace.warning(s_convertToTripDefinitionGuidableLocatnionIsEmptyDetailWithout);
            if (route.at(i).getPosition().get(NAV_LD_GEO_POS, position) && position.isValid())
                location.set(NAV_LD_GEO_POS, position);
            location.set(NAV_LD_NAV_ID, navId);
            start = navTripStart(start, location);
        } else if (route.at(i).m_details.getLocation().getText(NAV_LD_NAV_ID, navId)) {
            trace.warning(s_convertToTripDefinitionGuidableLocationIsEmptyFallbackToNavi);
            if (route.at(i).m_details.getLocation().get(NAV_LD_GEO_POS, position) && position.isValid())
                location.set(NAV_LD_GEO_POS, position);
            location.set(NAV_LD_NAV_ID, navId);
            start = navTripStart(start, location);
        } else {
            trace.warning(s_convertToTripDefinitionNoNavIdAnywhereFallbackToLocation);
            start = navTripStart(start, route.at(i).getPosition());
        }
        station.m_start = start;
        station.m_isActive = route.at(i).m_active;
        station.setCriteria(count, criteria.m_criteria);
    }
    return definition;
}

static inline void assignPoint(CNavRoutePoint &point, const CNavLocationDetails &details, const CNavRouteOption &option, int isActive)
{
    point.m_active = isActive;
    point.m_option = option;
    point.m_details = details;
}

const CNavRoute &navRoute(CNavRoute &route, const CGNavDevTestTrip &trip)
{
    CNavLocation location;
    int criteria[32];
    CNavRouteOption option;
    CNavRoutePoint point;
    CNavLocationDetails details;
    for (int i = 0; i < trip.stations().count(); i++) {
        int count = trip.at(i).m_criteriaCount;
        if (count >= 32)
            hbAssertFailed(1038, s_cGNavDevUtilCpp);
        for (int j = 0; j < count; j++)
            criteria[j] = trip.at(i).criterion(j);
        option = navRouteOption(option, criteria, count);
        location = navLocation(location, trip.at(i).m_start);
        details.setLocation(location);
        assignPoint(point, details, option, trip.at(i).m_isActive);
        route.appendPoint(point);
    }
    return route;
}
