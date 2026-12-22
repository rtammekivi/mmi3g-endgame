/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGNavDevEventC1Ei=0x08d7b97c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGAlternativSM.h"
#include "CGNavDevTypes.h"

extern const char s_functionRequestRGCalculateExclusiveFlags0xRoute[] __asm__("s_0983ec58");
extern const char s_noRRDActiveContinueCalculating[] __asm__("s_0983ec98");
extern const char s_rRDActiveWaitForRRDToBecomeInactive[] __asm__("s_0983ecc0");
extern const char s_receivedStartGuidanceRoutehandle[] __asm__("s_0983ecec");
extern const char s_noRRDActiveStartingGuidance[] __asm__("s_0983ed14");
extern const char s_receivedStopGuidance[] __asm__("s_0983ed38");
extern const char s_receivedStartGuidanceRoute[] __asm__("s_0983f1bc");
extern const char s_mPendingRoute[] __asm__("s_0983f1e0");
extern const char s_requestRGRemoveWayFillQueue[] __asm__("s_0983f1f4");
extern const char s_requestRGRemoveAllWaysCalled[] __asm__("s_0983f21c");
extern const char s_requestRGRemoveAllWaysGuidanceInactiveKillroute[] __asm__("s_0983f244");
extern const char s_foundHandleToKill[] __asm__("s_0983f280");
extern const char s_foundProtectedHandle[] __asm__("s_0983f29c");
extern const CHBTraceInfo traceTopicRGAlternative __asm__("d_09d0f4f8");

void CGNavDevRGAlternativSM::calculate(const CNavRoute &route, const int &isExclusive, const unsigned short &options)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_functionRequestRGCalculateExclusiveFlags0xRoute, isExclusive, options, route.toString().c_str());
    m_plannedRoute = route;
    m_isCalculation = 1;
    m_isStartByHandle = 0;
    m_isExclusive = isExclusive;
    m_options = options;
    if (!m_isRoadDistanceActive) {
        if (trace.isEnabled(64))
            trace.debug(s_noRRDActiveContinueCalculating);
        continueStartGuidance();
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_rRDActiveWaitForRRDToBecomeInactive);
        CGNavDevEvent event(5);
        sendEvent(event);
        m_isRoadDistanceCancelled = 1;
    }
}

void CGNavDevRGAlternativSM::startCalculatedGuidance(const int &routeHandle)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_receivedStartGuidanceRoutehandle, routeHandle);
    m_calculatedRouteHandle = routeHandle;
    m_pendingRoute = CNavRoute();
    m_isStartByHandle = 1;
    m_isCalculation = 0;
    if (!m_isRoadDistanceActive) {
        if (trace.isEnabled(64))
            trace.debug(s_noRRDActiveStartingGuidance);
        continueStartGuidance();
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_rRDActiveWaitForRRDToBecomeInactive);
        CGNavDevEvent event(5);
        sendEvent(event);
        m_isRoadDistanceCancelled = 1;
    }
}

void CGNavDevRGAlternativSM::stopGuidance()
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_receivedStopGuidance);
    if (m_isGuidanceActive == 1) {
        requestStopGuidance();
        setState(STATE_STOPPING_GUIDANCE);
    } else if (m_guidanceState == GUIDANCE_CALCULATING) {
        m_isStopPending = 1;
    }
}

void CGNavDevRGAlternativSM::startGuidance(const CNavRoute &route)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_receivedStartGuidanceRoute, route.toString().c_str());
    m_pendingRoute = route;
    m_isStartByHandle = 0;
    if (!(m_plannedRoute == m_pendingRoute) || m_hasStartPosition || m_plannedRoute.size() > 1)
        m_plannedRoute.removePoints();
    if (trace.isEnabled(64))
        trace.debug(s_mPendingRoute, m_pendingRoute.toString().c_str());
    m_isCalculation = 0;
    if (!m_isRoadDistanceActive) {
        if (trace.isEnabled(64))
            trace.debug(s_noRRDActiveStartingGuidance);
        continueStartGuidance();
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_rRDActiveWaitForRRDToBecomeInactive);
        CGNavDevEvent event(5);
        sendEvent(event);
        m_isRoadDistanceCancelled = 1;
    }
}

void CGNavDevRGAlternativSM::removeWay(const int &routeHandle)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_requestRGRemoveWayFillQueue, routeHandle);
    m_waysToKill.append(routeHandle);
    continueKillWays();
}

void CGNavDevRGAlternativSM::removeAllWays(const int &routeHandle)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (trace.isEnabled(64))
        trace.debug(stateText().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_requestRGRemoveAllWaysCalled, routeHandle);
    int handle = m_routeHandle;
    if (m_isExclusive == 1 && !(m_guidanceState == GUIDANCE_CALCULATING || m_guidanceState == GUIDANCE_ACTIVE)) {
        if (trace.isEnabled(64))
            trace.debug(s_requestRGRemoveAllWaysGuidanceInactiveKillroute);
        m_calculatedRouteHandle = 0;
        if (handle == 0)
            handle = 1;
        m_waysToKill.append(handle);
    }
    handle = -1;
    for (int i = 0; i < controller()->ways().count(); i++) {
        if (handle != controller()->ways().at(i).routeHandle()) {
            handle = controller()->ways().at(i).routeHandle();
            if (handle != routeHandle) {
                if (trace.isEnabled(64))
                    trace.debug(s_foundHandleToKill, handle);
                m_waysToKill.append(handle);
                if (handle == m_routeHandle) {
                    m_routeHandle = 0;
                    m_isRouteValid = 0;
                    controller()->setRG_CurrentRouteHandle(-1);
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_foundProtectedHandle, handle);
            }
        }
    }
    continueKillWays();
}
