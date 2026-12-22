/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN18CNavTripDefinitionC1Ei=0x08e31f4c _ZN18CNavTripDefinitionD1Ev=0x08e322b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRRDSM.h"

extern const char s_rRDSendingRequestRouteNewTripRoute[] __asm__("s_09849ebc");
extern const char s_rRDKillingRoute[] __asm__("s_09849ccc");
extern const char s_rRDEnteringStartRealRoadDistanceSt[] __asm__("s_09849d08");
extern const char s_rRDEnteringCancelRealRoadDistanceCalculationHandleSt[] __asm__("s_09849d34");
extern const CHBTraceInfo traceNavigationTopicRRD __asm__("d_09d0f7f4");

void CGNavDevRRDSM::requestTrip(const CNavRoute &route)
{
    CHBTrace trace(&traceNavigationTopicRRD);
    m_count = route.size();
    CNavTripDefinition definition(8);
    definition = navTripDefinition(definition, route);
    if (trace.isEnabled(64))
        trace.debug(s_rRDSendingRequestRouteNewTripRoute, route.toString().c_str());
    setState(STATE_WAITING_FOR_TRIP);
    CNavTripStart start;
    controller()->device().requests().newTrip(definition, 0, start);
}

void CGNavDevRRDSM::killRoute()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDKillingRoute, m_routeHandle);
    CGNavDevKillRoute *request = controller()->device().functions()->killRoute();
    request->setRouteHandle(m_routeHandle);
    request->prepare();
    request->send();
    setState(STATE_KILLING_ROUTE);
}

void CGNavDevRRDSM::startRealRoadDistance()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDEnteringStartRealRoadDistanceSt, stateName());
    setState(STATE_CALCULATING);
    CGNavDevRouteCalculation *request = controller()->device().functions()->routeCalculation();
    request->setRouteHandle(m_routeHandle);
    request->setCount(m_count);
    request->setDistanceUnit(2);
    request->setTimeUnit(3);
    request->setKind(1);
    request->setCommand(16);
    request->setOptions(0);
    request->prepare();
    request->send();
}

void CGNavDevRRDSM::cancelRealRoadDistance()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDEnteringCancelRealRoadDistanceCalculationHandleSt, m_routeHandle, stateName());
    setState(STATE_CANCELLING);
    CGNavDevRouteCalculation *request = controller()->device().functions()->routeCalculation();
    request->setRouteHandle(m_routeHandle);
    request->setCount(0);
    request->setDistanceUnit(2);
    request->setTimeUnit(3);
    request->setKind(1);
    request->setCommand(8);
    request->setOptions(0);
    request->prepare();
    request->send();
}
