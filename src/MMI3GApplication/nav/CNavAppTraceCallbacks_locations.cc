/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 _ZN24CNavNumberedDestinationsC1Ev=0x08131134 _ZN24CNavNumberedDestinationsD1Ev=0x081310c0 _ZN23CNavNumberedDestinationC1ERKiRK19CNavLocationDetails=0x08131154 _ZN23CNavNumberedDestinationD1Ev=0x0812fe48 _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN17CNavNumberedRouteC1ERKiRK9CNavRoute=0x08131170 _ZN17CNavNumberedRouteD1Ev=0x0812755c */
#include "CHBTrace.h"
#include "CNavNumberedLists.h"
#include "CSGNavProxies.h"

struct SDebugCommand;
struct SDebugArgument;

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, int *value) __asm__("FUN_0807c07c");
int getPredefinedLocation(int id, CNavLocation &location) __asm__("FUN_08130020");

extern const SDebugCommand poiEnterByLDCommand __asm__("d_09a6d304");
extern const SDebugArgument poiEnterByLDLocDesID __asm__("d_09a6d2f4");
extern const SDebugArgument poiEnterByLDCategoryLDID __asm__("d_09a6d2e4");
extern const SDebugCommand poiEnterByGeoIndexCommand __asm__("d_09a6d2c8");
extern const SDebugArgument poiEnterByGeoIndexPosition __asm__("d_09a6d2b8");
extern const SDebugArgument poiEnterByGeoIndexLocDesID __asm__("d_09a6d2a8");
extern const SDebugArgument poiEnterByGeoIndexCategoryLDID __asm__("d_09a6d298");
extern const SDebugCommand poiEnterByNameCommand __asm__("d_09a6d27c");
extern const SDebugArgument poiEnterByNameLocDesID __asm__("d_09a6d26c");
extern const SDebugArgument poiEnterByNameCategoryLDID __asm__("d_09a6d25c");
extern const SDebugCommand poiEnterByPhonenumberCommand __asm__("d_09a6d240");
extern const SDebugArgument poiEnterByPhonenumberLocDesID __asm__("d_09a6d230");
extern const SDebugCommand poiEnterByRouteCommand __asm__("d_09a6d214");
extern const SDebugArgument poiEnterByRouteLength __asm__("d_09a6d204");
extern const SDebugArgument poiEnterByRouteCorridor __asm__("d_09a6d1f4");
extern const SDebugArgument poiEnterByRouteCategoryLDID __asm__("d_09a6d1e4");
extern const SDebugArgument poiEnterByRouteEnableGeoIndex __asm__("d_09a6d1d4");
extern const SDebugCommand poiEnterBySurroundingCommand __asm__("d_09a6d1b8");
extern const SDebugArgument poiEnterBySurroundingPositionType __asm__("d_09a6d1a8");
extern const SDebugArgument poiEnterBySurroundingLocDesID __asm__("d_09a6d198");
extern const SDebugArgument poiEnterBySurroundingRadius __asm__("d_09a6d188");
extern const SDebugArgument poiEnterBySurroundingCategoryLDID __asm__("d_09a6d178");
extern const SNavLDElement *const predefinedLocations[] __asm__("d_09a3196c");
extern CSGNavListener navAppCallbackListener __asm__("d_09a6da88");
extern const SNavLDElement phoneNumberLocation[] __asm__("d_09a3195c");
extern const char s_separator[] __asm__("s_093ecbf0");
extern const char s_callbackPOIEnterByPhonenumberLocDesID[] __asm__("s_093f0850");
extern const char s_navAppCtrl[] __asm__("s_093ecbc8");
extern const char s_callbackPOIEnterByNameLocDesIDCategoryLDID[] __asm__("s_093f091c");
extern const char s_callbackPOIEnterByLDLocDesIDCategoryLDID[] __asm__("s_093f099c");
extern const char s_callbackPOIEnterByGeoIndexPositionLocDesIDCategoryLDID[] __asm__("s_093f0954");
extern const char s_callbackPOIEnterByRouteLengthCorridorCategoryLDEnableGeoIndex[] __asm__("s_093f08c8");
extern const char s_callbackPOIEnterBySurroundingLocDesIDPositionTypeRadius[] __asm__("s_093f0880");
extern const char s_callbackRICCalculateRouteP[] __asm__("s_093f0a1c");
extern const char s_empty[] __asm__("s_093ec9d0");
extern const char s_callbackRICAddRouteP[] __asm__("s_093f0a40");
extern const char s_callbackRGWPStartP[] __asm__("s_093f0a7c");
extern const char s_callbackRGStartP[] __asm__("s_093f0a98");
extern const char s_callbackRISetLocationP[] __asm__("s_093f0a5c");
extern const char s_callbackETCCreateMemoryPointP[] __asm__("s_093f0ab0");
extern const char s_callbackDMLastDestinationsReplaceAll[] __asm__("s_093f1208");
extern const char s_callbackDMRecentRoutesReplaceAll[] __asm__("s_093f12a4");
extern const CHBTraceInfo traceBaseTraceCallbacks __asm__("d_09a6dab0");

int callbackPoiEnterByPhonenumber() __asm__("FUN_0812ff5c");
int callbackPoiEnterByPhonenumber()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int locationId;
    readArgument(&poiEnterByPhonenumberCommand, &poiEnterByPhonenumberLocDesID, &locationId);
    trace.info(s_separator);
    trace.info(s_callbackPOIEnterByPhonenumberLocDesID, locationId);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    navApp->requestPOI_EnterByPhonenumber(&navAppCallbackListener, CNavLocation(phoneNumberLocation));
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiEnterByName() __asm__("FUN_08130364");
int callbackPoiEnterByName()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int locationId;
    int categoryId;
    readArgument(&poiEnterByNameCommand, &poiEnterByNameLocDesID, &locationId);
    readArgument(&poiEnterByNameCommand, &poiEnterByNameCategoryLDID, &categoryId);
    trace.info(s_separator);
    trace.info(s_callbackPOIEnterByNameLocDesIDCategoryLDID, locationId, categoryId);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavLocation location;
    CNavLocation category;
    if (getPredefinedLocation(locationId, location) && getPredefinedLocation(categoryId, category))
        navApp->requestPOI_EnterByName(&navAppCallbackListener, location, category);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiEnterByLD() __asm__("FUN_081305b4");
int callbackPoiEnterByLD()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int locationId;
    int categoryId;
    readArgument(&poiEnterByLDCommand, &poiEnterByLDLocDesID, &locationId);
    readArgument(&poiEnterByLDCommand, &poiEnterByLDCategoryLDID, &categoryId);
    trace.info(s_separator);
    trace.info(s_callbackPOIEnterByLDLocDesIDCategoryLDID, locationId, categoryId);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavLocation location;
    CNavLocation category;
    if (getPredefinedLocation(locationId, location) && getPredefinedLocation(categoryId, category))
        navApp->requestPOI_EnterByLD(&navAppCallbackListener, location, category);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiEnterByGeoIndex() __asm__("FUN_0813046c");
int callbackPoiEnterByGeoIndex()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int position;
    int locationId;
    int categoryId;
    readArgument(&poiEnterByGeoIndexCommand, &poiEnterByGeoIndexPosition, &position);
    readArgument(&poiEnterByGeoIndexCommand, &poiEnterByGeoIndexLocDesID, &locationId);
    readArgument(&poiEnterByGeoIndexCommand, &poiEnterByGeoIndexCategoryLDID, &categoryId);
    trace.info(s_separator);
    trace.info(s_callbackPOIEnterByGeoIndexPositionLocDesIDCategoryLDID, position, locationId, categoryId);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavLocation location;
    CNavLocation category;
    if (getPredefinedLocation(locationId, location) && getPredefinedLocation(categoryId, category))
        navApp->requestPOI_EnterByGeoIndex(&navAppCallbackListener, (unsigned)position, CNavGeoPos(), location, category);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiEnterByRoute() __asm__("FUN_08130254");
int callbackPoiEnterByRoute()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int length;
    int corridor;
    int categoryId;
    int enableGeoIndex;
    readArgument(&poiEnterByRouteCommand, &poiEnterByRouteLength, &length);
    readArgument(&poiEnterByRouteCommand, &poiEnterByRouteCorridor, &corridor);
    readArgument(&poiEnterByRouteCommand, &poiEnterByRouteCategoryLDID, &categoryId);
    readArgument(&poiEnterByRouteCommand, &poiEnterByRouteEnableGeoIndex, &enableGeoIndex);
    trace.info(s_separator);
    trace.info(s_callbackPOIEnterByRouteLengthCorridorCategoryLDEnableGeoIndex, length, corridor, categoryId, enableGeoIndex);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavLocation category;
    if (getPredefinedLocation(categoryId, category))
        navApp->requestPOI_EnterByRoute(&navAppCallbackListener, length, corridor, category, enableGeoIndex != 0);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackPoiEnterBySurrounding() __asm__("FUN_081300d8");
int callbackPoiEnterBySurrounding()
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    int positionType;
    int locationId;
    int radius;
    int categoryId;
    readArgument(&poiEnterBySurroundingCommand, &poiEnterBySurroundingPositionType, &positionType);
    readArgument(&poiEnterBySurroundingCommand, &poiEnterBySurroundingLocDesID, &locationId);
    readArgument(&poiEnterBySurroundingCommand, &poiEnterBySurroundingRadius, &radius);
    readArgument(&poiEnterBySurroundingCommand, &poiEnterBySurroundingCategoryLDID, &categoryId);
    trace.info(s_separator);
    trace.info(s_callbackPOIEnterBySurroundingLocDesIDPositionTypeRadius, locationId, positionType, radius);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CNavGeoPos position;
        location.get(NAV_LD_GEO_POS, position);
        CNavLocation category;
        if (getPredefinedLocation(categoryId, category)) {
            CNavLocation emptyCategory;
            navApp->requestPOI_EnterBySurrounding(&navAppCallbackListener, (unsigned)positionType, position, radius, emptyCategory);
        }
    }
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackRicCalculateRoute(int locationId) __asm__("FUN_08130858");
int callbackRicCalculateRoute(int locationId)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackRICCalculateRouteP, locationId);
    trace.info(s_separator);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        navApp->requestRIC_CalculateRoute(&navAppCallbackListener, CNavRoute(CNavLocationDetails(location, CHBString(s_empty)), CNavRouteOption()));
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
        return 1;
    }
    return 0;
}

int callbackRicAddRoute(int locationId) __asm__("FUN_081309a4");
int callbackRicAddRoute(int locationId)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackRICAddRouteP, locationId);
    trace.info(s_separator);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        navApp->requestRIC_AddRoute(&navAppCallbackListener, CNavRoute(CNavLocationDetails(location, CHBString(s_empty)), CNavRouteOption()));
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
        return 1;
    }
    return 0;
}

int callbackRgWpStart(int locationId) __asm__("FUN_08130c00");
int callbackRgWpStart(int locationId)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackRGWPStartP, locationId);
    trace.info(s_separator);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        navApp->requestRG_WP_Start(CNavRoute(CNavLocationDetails(location, CHBString(s_empty)), CNavRouteOption()));
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
        return 1;
    }
    return 0;
}

int callbackRgStart(int locationId) __asm__("FUN_08130d44");
int callbackRgStart(int locationId)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackRGStartP, locationId);
    trace.info(s_separator);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        navApp->requestRG_Start(CNavRoute(CNavLocationDetails(location, CHBString(s_empty)), CNavRouteOption()));
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
        return 1;
    }
    return 0;
}

int callbackRiSetLocation(int locationId) __asm__("FUN_08130af0");
int callbackRiSetLocation(int locationId)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackRISetLocationP, locationId);
    trace.info(s_separator);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        navApp->requestRI_SetLocation(&navAppCallbackListener, CNavLocationDetails(location, CHBString(s_empty)), 1);
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
        return 1;
    }
    return 0;
}

int callbackEtcCreateMemoryPoint(int locationId) __asm__("FUN_08130e88");
int callbackEtcCreateMemoryPoint(int locationId)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackETCCreateMemoryPointP, locationId);
    trace.info(s_separator);
    CNavLocation location;
    if (getPredefinedLocation(locationId, location)) {
        CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
        navApp->requestETC_CreateMemoryPoint(&navAppCallbackListener, location);
        CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
        return 1;
    }
    return 0;
}

int callbackDmLastDestinationsReplaceAll(int count) __asm__("FUN_0813316c");
int callbackDmLastDestinationsReplaceAll(int count)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackDMLastDestinationsReplaceAll);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavNumberedDestinations destinations;
    for (int i = 0; i < count; i++) {
        CNavLocation location;
        if (getPredefinedLocation(i, location))
            destinations.append(CNavNumberedDestination((unsigned)i, CNavLocationDetails(location, CHBString(s_empty))));
    }
    navApp->requestDM_LastDestinations_ReplaceAll(&navAppCallbackListener, destinations);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int callbackDmRecentRoutesReplaceAll(int count) __asm__("FUN_08133748");
int callbackDmRecentRoutesReplaceAll(int count)
{
    CHBTrace trace(&traceBaseTraceCallbacks);
    trace.info(s_separator);
    trace.info(s_callbackDMRecentRoutesReplaceAll);
    trace.info(s_separator);
    CSGNavLiPoiProxy *navApp = CSGNavLiPoiProxy::getInstance(s_navAppCtrl);
    CNavNumberedRoutes routes;
    for (int i = 0; i < count; i++) {
        CNavLocation location;
        if (getPredefinedLocation(i, location))
            routes.append(CNavNumberedRoute((unsigned)i, CNavRoute(CNavLocationDetails(location, CHBString(s_empty)), CNavRouteOption())));
    }
    navApp->requestDM_RecentRoutes_ReplaceAll(&navAppCallbackListener, routes);
    CSGNavLiPoiProxy::releaseInstance(s_navAppCtrl);
    return 1;
}

int getPredefinedLocation(int id, CNavLocation &location)
{
    if (id == 99) {
        location = CNavLocation(predefinedLocations[19]);
        CNavLocationEntry entry;
        entry.setCriterion(NAV_LD_NAV_ID);
        location.append(0, entry);
        return 1;
    }
    for (int i = 0; predefinedLocations[i] != 0; i++) {
        if (i == id) {
            location = CNavLocation(predefinedLocations[id]);
            return 1;
        }
    }
    return 0;
}
