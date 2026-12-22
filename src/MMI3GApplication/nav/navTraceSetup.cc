/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTraceSetup.h"

extern CNavTraceChannel wayIteratorError __asm__("d_09b9e6fc");
extern CNavTraceChannel wayIteratorWarning __asm__("d_09b9e70c");
extern CNavTraceChannel wayIteratorInfo __asm__("d_09b9e71c");
extern const char s_wayIterator[] __asm__("s_0942395c");

extern CNavTraceChannel routeDistanceError __asm__("d_09b9e744");
extern CNavTraceChannel routeDistanceWarning __asm__("d_09b9e754");
extern CNavTraceChannel routeDistanceInfo __asm__("d_09b9e764");
extern const char s_routeDistance[] __asm__("s_09423e38");

extern CNavTraceChannel porPoiError __asm__("d_09b9e774");
extern CNavTraceChannel porPoiWarning __asm__("d_09b9e794");
extern CNavTraceChannel porPoiInfo __asm__("d_09b9e784");
extern const char s_porPoi[] __asm__("s_09423e3c");

extern CNavTraceChannel mrdCalculationError __asm__("d_09b9e7a4");
extern CNavTraceChannel mrdCalculationWarning __asm__("d_09b9e7c4");
extern CNavTraceChannel mrdCalculationInfo __asm__("d_09b9e7b4");
extern const char s_mrdCalculation[] __asm__("s_09424238");

extern CNavTraceChannel maneuverListError __asm__("d_09b9e7d4");
extern CNavTraceChannel maneuverListWarning __asm__("d_09b9e7f4");
extern CNavTraceChannel maneuverListInfo __asm__("d_09b9e7e4");
extern const char s_maneuverList[] __asm__("s_09424834");

extern CNavTraceChannel routeListError __asm__("d_09b9e804");
extern CNavTraceChannel routeListWarning __asm__("d_09b9e824");
extern CNavTraceChannel routeListInfo __asm__("d_09b9e814");
extern const char s_routeList[] __asm__("s_09424894");

void setupWayIteratorTrace() __asm__("FUN_0822a450");
void setupRouteDistanceTrace() __asm__("FUN_0822bf64");
void setupPorPoiTrace() __asm__("FUN_0822c048");
void setupMrdCalculationTrace() __asm__("FUN_0822db34");
void setupManeuverListTrace() __asm__("FUN_0822f45c");
void setupRouteListTrace() __asm__("FUN_0822f540");

void setupWayIteratorTrace()
{
    setNavTraceTarget(0);
    setupErrorChannel(wayIteratorError, s_wayIterator);
    setupWarningChannel(wayIteratorWarning, s_wayIterator);
    setupInfoChannel(wayIteratorInfo, s_wayIterator);
}

void setupRouteDistanceTrace()
{
    setNavTraceTarget(0);
    setupErrorChannel(routeDistanceError, s_routeDistance);
    setupWarningChannel(routeDistanceWarning, s_routeDistance);
    setupInfoChannel(routeDistanceInfo, s_routeDistance);
}

void setupPorPoiTrace()
{
    setNavTraceTarget(0);
    setupErrorChannel(porPoiError, s_porPoi);
    setupWarningChannel(porPoiWarning, s_porPoi);
    setupInfoChannel(porPoiInfo, s_porPoi);
}

void setupMrdCalculationTrace()
{
    setNavTraceTarget(0);
    setupErrorChannel(mrdCalculationError, s_mrdCalculation);
    setupWarningChannel(mrdCalculationWarning, s_mrdCalculation);
    setupInfoChannel(mrdCalculationInfo, s_mrdCalculation);
}

void setupManeuverListTrace()
{
    setNavTraceTarget(0);
    setupErrorChannel(maneuverListError, s_maneuverList);
    setupWarningChannel(maneuverListWarning, s_maneuverList);
    setupInfoChannel(maneuverListInfo, s_maneuverList);
}

void setupRouteListTrace()
{
    setNavTraceTarget(0);
    setupErrorChannel(routeListError, s_routeList);
    setupWarningChannel(routeListWarning, s_routeList);
    setupInfoChannel(routeListInfo, s_routeList);
}
