/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CGNavDevEventC1Ei=0x08d7b97c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavDevCtrl.h"

extern const char s_receivedErrorInDetailGetGiveUp[] __asm__("s_0983f7ac");
extern const char s_warnUnexpectedCallOfCGNavDevRGSMProcessDetailGetError[] __asm__("s_0983f7d4");
extern const char s_receivedResultOfDetailGetLd[] __asm__("s_0983ff00");
extern const char s_warnUnexpectedCallOfCGNavDevRGSMProcessDetailGet[] __asm__("s_0983ff28");
extern const char s_rGSendInternalEventActiveState[] __asm__("s_0983fb78");
extern const char s_format[] __asm__("s_0983fba4");
extern const char s_sDisconnected[] __asm__("s_0983fba8");
extern const char s_sIdle[] __asm__("s_0983fbb8");
extern const char s_sStartGuidanceStoppingRoute[] __asm__("s_0983fbc0");
extern const char s_sStartGuidanceKillingRoute[] __asm__("s_0983fbe0");
extern const char s_sStartGuidanceDetailGetOfStartPosition[] __asm__("s_0983fbfc");
extern const char s_sStartGuidanceCreatingNewTrip[] __asm__("s_0983fc24");
extern const char s_sStartGuidanceStartingGuidance[] __asm__("s_0983fc44");
extern const char s_sGuidanceRunning[] __asm__("s_0983fc64");
extern const char s_sStoppingGuidance[] __asm__("s_0983fc78");
extern const char s_sGuidanceStopped[] __asm__("s_0983fc8c");
extern const char s_sCalculating[] __asm__("s_0983fca0");
extern const char s_stateMGuidanceStateMRouteHandleMCancelRRD[] __asm__("s_0983fcb0");
extern const char s_stateMGuidanceStateMCancelRRD[] __asm__("s_0983fcf8");
extern const CHBTraceInfo traceNavigationTopicRG __asm__("d_09d0f510");

void CGNavDevRGSM::processEvent(const CGNavDevEvent &event)
{
    if (event.type() == 4) {
        if (m_isRoadDistanceActive != event.isActive())
            setRoadDistanceActive(event.isActive());
    } else {
        CGNavDevMachine::processEvent(event);
    }
}

void CGNavDevRGSM::reset()
{
    m_route = CNavRoute();
    m_pendingRoute = CNavRoute();
    m_routeHandle = 0;
    m_activeRouteHandle = 0;
    m_isRouteValid = 0;
    setGuidanceState(GUIDANCE_INACTIVE);
    setState(STATE_IDLE);
    m_time = 0;
    m_destinationId = -1;
    m_isDestinationReached = 0;
    m_isBlockActive = 0;
    m_direction = 0;
    m_distance = 0;
    m_isRoadDistanceActive = 0;
    m_isRoadDistanceCancelled = 0;
    m_isRestartedAfterReboot = 0;
    m_isBlocked = 0;
    m_isGuidanceActive = 0;
    m_changeRequest = 0;
    m_isStopPending = 0;
    m_hasStartPosition = 0;
    observe(0x264, 0);
    CGNavDevMachine::reset();
}

void CGNavDevRGSM::onDetailGetError()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (state() == STATE_GETTING_START_DETAILS) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorInDetailGetGiveUp);
        m_hasStartPosition = 0;
        setGuidanceState(GUIDANCE_INACTIVE);
        setState(STATE_IDLE);
        return;
    }
    trace.warning(s_warnUnexpectedCallOfCGNavDevRGSMProcessDetailGetError);
}

void CGNavDevRGSM::onDetailGet()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (state() == STATE_GETTING_START_DETAILS) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedResultOfDetailGetLd, m_detailGet.location().toString().c_str());
        CNavGeoPos position;
        m_detailGet.location().get(NAV_LD_GEO_POS, position);
        if (position.isValid()) {
            m_startPosition.clear();
            m_startPosition.set(NAV_LD_GEO_POS, position);
        }
        requestNewTrip(m_pendingRoute);
        setState(STATE_CREATING_TRIP);
        return;
    }
    trace.warning(s_warnUnexpectedCallOfCGNavDevRGSMProcessDetailGet);
}

void CGNavDevRGSM::setGuidanceState(int guidanceState)
{
    CHBTrace trace(&traceNavigationTopicRG);
    CGNavDevEvent event(6);
    switch (guidanceState) {
    case GUIDANCE_INACTIVE:
        m_isGuidanceActive = 0;
        controller()->setRG_CurrentRouteHandle(m_routeHandle);
        controller()->setRG_RouteGuidanceState(0);
        event.setActive(0);
        event.setState(1);
        break;
    case GUIDANCE_PLANNING_FAILED:
        controller()->setRG_CurrentRouteHandle(m_routeHandle);
        controller()->setRG_RouteCalculateState(3);
        event.setActive(0);
        event.setState(1);
        break;
    case GUIDANCE_FAILED:
        m_isStopPending = 0;
        m_isGuidanceActive = 0;
        controller()->setRG_CurrentRouteHandle(m_routeHandle);
        controller()->setRG_RouteGuidanceState(4);
        event.setActive(0);
        event.setState(1);
        break;
    case GUIDANCE_CALCULATING:
        if (guidanceState != m_guidanceState) {
            controller()->setRG_CurrentRouteHandle(-1);
            controller()->setRG_RouteGuidanceState(1);
        }
        event.setActive(0);
        event.setState(2);
        break;
    case GUIDANCE_ACTIVE:
        if (m_isStopPending == 1) {
            m_isStopPending = 0;
            requestStopGuidance();
            setState(STATE_STOPPING_GUIDANCE);
        } else {
            m_isGuidanceActive = 1;
            setState(STATE_GUIDANCE_RUNNING);
            controller()->setRG_CurrentRouteHandle(m_routeHandle);
            m_activeRouteHandle = m_routeHandle;
            controller()->setRG_RouteGuidanceState(2);
            event.setActive(1);
            event.setState(1);
        }
        break;
    case GUIDANCE_STOPPED:
        m_isGuidanceActive = 0;
        controller()->setRG_RouteGuidanceState(3);
        event.setActive(0);
        event.setState(1);
        break;
    case GUIDANCE_PLANNING:
        if (guidanceState != m_guidanceState) {
            controller()->setRG_CurrentRouteHandle(-1);
            controller()->setRG_RouteCalculateState(1);
        }
        event.setActive(0);
        event.setState(2);
        break;
    case GUIDANCE_PLANNED:
        controller()->setRG_CurrentRouteHandle(m_routeHandle);
        controller()->setRG_RouteCalculateState(2);
        event.setActive(0);
        event.setState(1);
        break;
    }
    m_guidanceState = guidanceState;
    if (trace.isEnabled(64))
        trace.debug(s_rGSendInternalEventActiveState, event.isActive(), event.state());
    sendEvent(event);
}

const char *CGNavDevRGSM::stateName() const
{
    const char *name;
    switch (state()) {
    default:
        name = s_format;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_IDLE:
        name = s_sIdle;
        break;
    case STATE_STOPPING_ROUTE:
        name = s_sStartGuidanceStoppingRoute;
        break;
    case STATE_KILLING_ROUTE:
        name = s_sStartGuidanceKillingRoute;
        break;
    case STATE_GETTING_START_DETAILS:
        name = s_sStartGuidanceDetailGetOfStartPosition;
        break;
    case STATE_CREATING_TRIP:
        name = s_sStartGuidanceCreatingNewTrip;
        break;
    case STATE_STARTING_GUIDANCE:
        name = s_sStartGuidanceStartingGuidance;
        break;
    case STATE_GUIDANCE_RUNNING:
        name = s_sGuidanceRunning;
        break;
    case STATE_STOPPING_GUIDANCE:
        name = s_sStoppingGuidance;
        break;
    case STATE_GUIDANCE_STOPPED:
        name = s_sGuidanceStopped;
        break;
    case STATE_CALCULATING:
        name = s_sCalculating;
        break;
    }
    return name;
}

CHBString CGNavDevRGSM::stateText() const
{
    CHBString text;
    if (m_isRouteValid)
        text.format(s_stateMGuidanceStateMRouteHandleMCancelRRD, name().c_str(), stateName(), state(), m_guidanceState, m_routeHandle, m_isRoadDistanceCancelled);
    else
        text.format(s_stateMGuidanceStateMCancelRRD, name().c_str(), stateName(), state(), m_guidanceState, m_isRoadDistanceCancelled);
    return text;
}
