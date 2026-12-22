/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavLocationD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGAlternativSM.h"
#include "CGNavDevTypes.h"

extern const char s_receivedNEWROUTEARRIVEDGuidanceState[] __asm__("s_0983f000");
extern const char s_setGuidanceStateToPlanned[] __asm__("s_0983f030");
extern const char s_receivedResultOfDetailGetLd[] __asm__("s_0983f134");
extern const char s_cALCIsOFFCallRequestNewTripWithPendingRoute[] __asm__("s_0983ee24");
extern const char s_cALCIsONCallRequestNewTripWithPlanningRoute[] __asm__("s_0983ee58");
extern const char s_warnUnexpectedCallOfCGNavDevRGAlternativSMProcessDetailGet[] __asm__("s_0983f15c");
extern const char s_state[] __asm__("s_0983f108");
extern const char s_receivedRouteKillRoute[] __asm__("s_0983eddc");
extern const char s_startWithRHCallStartGuidanceWithRH[] __asm__("s_0983edf8");
extern const char s_receivedRouteKillRouteAlternative[] __asm__("s_0983ee8c");
extern const char s_receivedNewTripRoutehandle[] __asm__("s_0983eeb4");
extern const char s_warningReceivedRouteHandle0InRouteNewTripAbortStartingOfRout[] __asm__("s_0983eed8");
extern const char s_receivedRouteCalculateExRh[] __asm__("s_0983ef2c");
extern const char s_receivedRGStopGuidance[] __asm__("s_0983ef50");
extern const char s_errorReceivedErrorInRouteNewTripStopStartingOfRouteGuidanceR[] __asm__("s_0983ef6c");
extern const char s_receivedRouteCalculateExERROR[] __asm__("s_0983efc0");
extern const char s_receivedKillRouteERROR[] __asm__("s_0983efe4");
extern const CHBTraceInfo traceTopicRGAlternative __asm__("d_09d0f4f8");

void CGNavDevRGAlternativSM::processEvent(const CGNavDevEvent &event)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (event.type() == 7) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedNEWROUTEARRIVEDGuidanceState, m_guidanceState);
        if (m_guidanceState == GUIDANCE_PLANNING) {
            if (trace.isEnabled(64))
                trace.debug(s_setGuidanceStateToPlanned);
            setGuidanceState(GUIDANCE_PLANNED);
        }
    } else {
        CGNavDevRGSM::processEvent(event);
    }
}

void CGNavDevRGAlternativSM::onDetailGet()
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (state() == STATE_GETTING_START_DETAILS) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedResultOfDetailGetLd, m_detailGet.location().toString().c_str());
        CNavGeoPos position;
        m_detailGet.location().get(NAV_LD_GEO_POS, position);
        if (position.isValid()) {
            m_startPosition.clear();
            m_startPosition.set(NAV_LD_GEO_POS, position);
        }
        if (!m_isCalculation) {
            if (trace.isEnabled(64))
                trace.debug(s_cALCIsOFFCallRequestNewTripWithPendingRoute);
            requestNewTrip(m_pendingRoute);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_cALCIsONCallRequestNewTripWithPlanningRoute);
            requestNewTrip(m_plannedRoute);
        }
        setState(STATE_CREATING_TRIP);
        return;
    }
    trace.warning(s_warnUnexpectedCallOfCGNavDevRGAlternativSMProcessDetailGet);
}

CHBString CGNavDevRGAlternativSM::stateText() const
{
    CHBString text;
    text.format(s_state, name().c_str(), stateName(), state());
    return text;
}

void CGNavDevRGAlternativSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (message.functionId() == 0x263 && state() == STATE_KILLING_ROUTE) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRouteKillRoute);
        m_isKillingRoute = 0;
        continueKillWays();
        m_routeHandle = 0;
        m_isRouteValid = 0;
        if (m_hasStartPosition) {
            requestDetails();
            setState(STATE_GETTING_START_DETAILS);
        } else if (m_isStartByHandle == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_startWithRHCallStartGuidanceWithRH);
            m_routeHandle = m_calculatedRouteHandle;
            requestStartGuidance();
            setState(STATE_STARTING_GUIDANCE);
        } else {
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
        return;
    }
    if (message.functionId() == 0x263) {
        m_isKillingRoute = 0;
        if (m_isExclusive == 1) {
            m_routeHandle = 0;
            m_isRouteValid = 0;
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_receivedRouteKillRouteAlternative);
        }
        continueKillWays();
        return;
    }
    if (message.functionId() == 0x260 && state() == STATE_CREATING_TRIP) {
        unsigned short handle = controller()->device().functions()->newTrip()->routeHandle().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedNewTripRoutehandle, handle);
        m_hasStartPosition = 0;
        if (handle != 0) {
            m_isRouteValid = 1;
            m_routeHandle = handle;
            controller()->setRG_CurrentRouteHandle(m_routeHandle);
            if (!m_isCalculation) {
                requestStartGuidance();
                setState(STATE_STARTING_GUIDANCE);
            } else {
                requestCalculateRoute();
                setState(STATE_CALCULATING);
            }
        } else {
            trace.warning(s_warningReceivedRouteHandle0InRouteNewTripAbortStartingOfRout);
            m_routeHandle = 0;
            m_isRouteValid = 0;
            if (!m_isCalculation)
                setGuidanceState(GUIDANCE_FAILED);
            else
                setGuidanceState(GUIDANCE_PLANNING_FAILED);
            setState(STATE_IDLE);
        }
        return;
    }
    if (message.functionId() == 0xf65 && state() == STATE_CALCULATING) {
        unsigned short handle = controller()->device().functions()->calculateRoute()->routeHandle().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedRouteCalculateExRh, handle);
        m_calculatedRouteHandle = handle;
        m_routeHandle = handle;
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x275 && state() == STATE_STOPPING_ROUTE) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGStopGuidance);
        onRouteGuidanceStopped();
        if (m_isCalculation == 1)
            setGuidanceState(GUIDANCE_STOPPED);
        killRoute(0);
        setState(STATE_KILLING_ROUTE);
        return;
    }
    CGNavDevRGSM::processMessage(message);
}

void CGNavDevRGAlternativSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicRGAlternative);
    if (message.functionId() == 0x260 && state() == STATE_CREATING_TRIP) {
        trace.error(s_errorReceivedErrorInRouteNewTripStopStartingOfRouteGuidanceR, m_pendingRoute.toString().c_str());
        m_routeHandle = 0;
        m_isRouteValid = 0;
        m_hasStartPosition = 0;
        if (!m_isCalculation)
            setGuidanceState(GUIDANCE_FAILED);
        else
            setGuidanceState(GUIDANCE_PLANNING_FAILED);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0xf65 && state() == STATE_CALCULATING) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRouteCalculateExERROR);
        m_calculatedRouteHandle = -1;
        setGuidanceState(GUIDANCE_PLANNING_FAILED);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x263) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedKillRouteERROR);
        m_isKillingRoute = 0;
        continueKillWays();
    }
    CGNavDevRGSM::processError(message);
}
