/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN18CNavTripDefinitionC1Ei=0x08e31f4c _ZN18CNavTripDefinitionD1Ev=0x08e322b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGAlternativSM.h"
#include "CGNavDevTypes.h"

extern const char s_sendingRPCalculateExRouteHandle[] __asm__("s_0983f0e0");
extern const char s_sendingRouteKillingRouteParameterRouteHandle[] __asm__("s_0983ed50");
extern const char s_routeKillingRouteUseMRouteHandle[] __asm__("s_0983ed88");
extern const char s_routeKillingRouteUseDefault[] __asm__("s_0983edb4");
extern const char s_continueKillWaysCalled[] __asm__("s_0983f1a0");
extern const char s_sendingRequestRouteNewTripRoute[] __asm__("s_0983f2bc");
extern const char s_continuePossiblyDelayedStartGuidanceExclMPendingRoute[] __asm__("s_0983f054");
extern const char s_startingPreplannedRoute[] __asm__("s_0983f098");
extern const char s_startNewTrip[] __asm__("s_0983f0bc");
extern const char s_cALCIsOFFCallRequestNewTripWithPendingRoute[] __asm__("s_0983ee24");
extern const char s_cALCIsONCallRequestNewTripWithPlanningRoute[] __asm__("s_0983ee58");
extern const char s_killOldRoute[] __asm__("s_0983f0cc");
extern const CHBTraceInfo traceTopicRGAlternative __asm__("d_09d0f4f8");

void CGNavDevRGAlternativSM::requestCalculateRoute()
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRPCalculateExRouteHandle, m_routeHandle);
    observe(0xf65, 1);
    CGNavDevCalculateRoute *request = controller()->device().functions()->calculateRoute();
    if (m_routeHandle != 0)
        request->setRouteHandle(m_routeHandle);
    else
        request->setRouteHandle(1);
    request->setOptions(m_options);
    request->prepare();
    request->send();
}

void CGNavDevRGAlternativSM::killRoute(int routeHandle)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRouteKillingRouteParameterRouteHandle, routeHandle);
    if (routeHandle == 0) {
        if (m_routeHandle != 0) {
            routeHandle = m_routeHandle;
            if (trace.isEnabled(64))
                trace.debug(s_routeKillingRouteUseMRouteHandle, routeHandle);
        } else {
            routeHandle = 1;
            if (trace.isEnabled(64))
                trace.debug(s_routeKillingRouteUseDefault, routeHandle);
        }
    }
    m_isKillingRoute = 1;
    observe(0x263, 1);
    CGNavDevKillRoute *request = controller()->device().functions()->killRoute();
    request->setRouteHandle(routeHandle);
    request->prepare();
    request->send();
}

void CGNavDevRGAlternativSM::continueKillWays()
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(s_continueKillWaysCalled);
    if (m_waysToKill.count() > 0 && !m_isKillingRoute) {
        const int &routeHandle = m_waysToKill.at(0);
        killRoute(routeHandle);
        m_waysToKill.remove(0, 0);
    }
}

void CGNavDevRGAlternativSM::requestNewTrip(const CNavRoute &route)
{
    CHBTrace trace(&traceTopicRGAlternative);
    m_route = route;
    CNavTripDefinition definition(8);
    definition = navTripDefinition(definition, route);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRequestRouteNewTripRoute, route.toString().c_str());
    if (!m_isCalculation)
        setGuidanceState(GUIDANCE_CALCULATING);
    else
        setGuidanceState(GUIDANCE_PLANNING);
    observe(0x260, 1);
    CNavTripStart start;
    if (m_hasStartPosition)
        start = navTripStart(start, m_startPosition);
    controller()->device().requests().newTrip(definition, 0, start);
}

void CGNavDevRGAlternativSM::continueStartGuidance()
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_continuePossiblyDelayedStartGuidanceExclMPendingRoute, m_isExclusive, m_pendingRoute.toString().c_str());
    if (!m_isCalculation)
        setGuidanceState(GUIDANCE_CALCULATING);
    else
        setGuidanceState(GUIDANCE_PLANNING);
    switch (state()) {
    case STATE_GUIDANCE_RUNNING:
    case STATE_STOPPING_GUIDANCE:
        if (m_isExclusive == 1) {
            requestStopGuidance();
            setState(STATE_STOPPING_ROUTE);
        } else if (m_isStartByHandle == 1) {
            if (m_isGuidanceActive) {
                requestStopGuidance();
                setState(STATE_STOPPING_ROUTE);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_startingPreplannedRoute, m_calculatedRouteHandle, m_pendingRoute.toString().c_str());
                m_routeHandle = m_calculatedRouteHandle;
                requestStartGuidance();
                setState(STATE_STARTING_GUIDANCE);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_startNewTrip);
            if (!m_isCalculation) {
                if (m_isGuidanceActive) {
                    requestStopGuidance();
                    setState(STATE_STOPPING_ROUTE);
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(s_cALCIsOFFCallRequestNewTripWithPendingRoute);
                    requestNewTrip(m_pendingRoute);
                    setState(STATE_CREATING_TRIP);
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_cALCIsONCallRequestNewTripWithPlanningRoute);
                requestNewTrip(m_plannedRoute);
                setState(STATE_CREATING_TRIP);
            }
        }
        break;
    default:
        if (!m_isCalculation && m_calculatedRouteHandle > 0 && m_plannedRoute == m_pendingRoute) {
            if (trace.isEnabled(64))
                trace.debug(s_startingPreplannedRoute, m_calculatedRouteHandle, m_pendingRoute.toString().c_str());
            m_routeHandle = m_calculatedRouteHandle;
            requestStartGuidance();
            setState(STATE_STARTING_GUIDANCE);
        } else if (m_isStartByHandle == 1) {
            if (m_isGuidanceActive) {
                requestStopGuidance();
                setState(STATE_STOPPING_ROUTE);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_startingPreplannedRoute, m_calculatedRouteHandle, m_pendingRoute.toString().c_str());
                m_routeHandle = m_calculatedRouteHandle;
                requestStartGuidance();
                setState(STATE_STARTING_GUIDANCE);
            }
        } else if (m_isExclusive == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_killOldRoute);
            m_calculatedRouteHandle = 0;
            killRoute(0);
            setState(STATE_KILLING_ROUTE);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_startNewTrip);
            if (!m_isCalculation) {
                if (trace.isEnabled(64))
                    trace.debug(s_cALCIsOFFCallRequestNewTripWithPendingRoute);
                requestNewTrip(m_pendingRoute);
                setState(STATE_CREATING_TRIP);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_cALCIsONCallRequestNewTripWithPlanningRoute);
                requestNewTrip(m_plannedRoute);
                setState(STATE_CREATING_TRIP);
            }
        }
        break;
    }
}
