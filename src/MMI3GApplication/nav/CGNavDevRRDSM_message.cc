/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN21CGNavDevRouteDistanceC1Ev=0x08339e90 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRRDSM.h"

extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_098499a0");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_098499e0");
extern const char s_rRDCalcStateArrived[] __asm__("s_09849a20");
extern const char s_rRDCancelEventArrivedState[] __asm__("s_09849a3c");
extern const char s_rRDNEWTRIPArrivedState[] __asm__("s_09849a64");
extern const char s_rRDRealroaddistanceRouteHandle[] __asm__("s_09849a88");
extern const char s_rRDMCancelRealRoadDistanceCalculation[] __asm__("s_09849ab0");
extern const char s_rRDNewTripWithHandle0ArrivedSomethingGoesWrongAbortThisTry[] __asm__("s_09849adc");
extern const char s_rRDStartingRealRoadDistanceCalculation[] __asm__("s_09849b28");
extern const char s_rRDNewTripedArrivedInWrongState[] __asm__("s_09849b58");
extern const char s_rRDEnteringProcessReorderTripDefinitionStateCancel[] __asm__("s_09849ba8");
extern const char s_rRDEnteringProcessReorderTripDefinitionErrorState[] __asm__("s_09849be8");
extern const char s_rRDEnteringProcessDistanceTimeInfoGetState[] __asm__("s_09849c24");
extern const char s_rRDGetDistanceTimeInfo[] __asm__("s_09849c58");
extern const char s_rRDLeavingProcessDistanceTimeInfoGet[] __asm__("s_09849c7c");
extern const char s_format[] __asm__("s_09849e40");
extern const char s_sDisconnected[] __asm__("s_09849e44");
extern const char s_sIdle[] __asm__("s_09849e54");
extern const char s_sWaitForTrip[] __asm__("s_09849e5c");
extern const char s_sWaitForReorder[] __asm__("s_09849e6c");
extern const char s_sDistTimeActive[] __asm__("s_09849e7c");
extern const char s_sCancelDistTime[] __asm__("s_09849e8c");
extern const char s_sKillRoute[] __asm__("s_09849e9c");
extern const CHBTraceInfo traceNavigationTopicRRD __asm__("d_09d0f7f4");

void CGNavDevRRDSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (message.functionId() == 0x260) {
        processNewTrip();
        return;
    }
    if (message.functionId() == 0xd65) {
        processReorderTripDefinition();
        return;
    }
    if (message.functionId() == 0x263) {
        processKillRoute();
        return;
    }
    if (message.functionId() == 0xd64) {
        processDistanceTimeInfoGet();
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevRRDSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (message.functionId() == 0x260) {
        processNewTripError();
        return;
    }
    if (message.functionId() == 0xd65) {
        processReorderTripDefinitionError();
        return;
    }
    trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevRRDSM::processEvent(const CGNavDevEvent &event)
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (event.type() == 6) {
        if (trace.isEnabled(64))
            trace.debug(s_rRDCalcStateArrived, event.state());
        if (m_calculationState != event.state())
            setCalculationState(event.state());
    } else if (event.type() == 5) {
        if (trace.isEnabled(64))
            trace.debug(s_rRDCancelEventArrivedState, stateName());
        cancel();
    } else {
        CGNavDevMachine::processEvent(event);
    }
}

void CGNavDevRRDSM::processNewTrip()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDNEWTRIPArrivedState, stateName());
    if (state() == STATE_WAITING_FOR_TRIP) {
        m_routeHandle = (unsigned short)controller()->device().functions()->newTrip()->routeHandle().get();
        if (trace.isEnabled(64))
            trace.debug(s_rRDRealroaddistanceRouteHandle, m_routeHandle);
        if (trace.isEnabled(64))
            trace.debug(s_rRDMCancelRealRoadDistanceCalculation, m_isCancelled);
        if (m_routeHandle == 0) {
            if (trace.isEnabled(64))
                trace.debug(s_rRDNewTripWithHandle0ArrivedSomethingGoesWrongAbortThisTry);
            checkPending();
            m_routeHandle = -1;
            return;
        }
        if (!m_isCancelled) {
            if (trace.isEnabled(64))
                trace.debug(s_rRDStartingRealRoadDistanceCalculation);
            startRealRoadDistance();
            setState(STATE_CALCULATING);
        } else {
            killRoute();
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_rRDNewTripedArrivedInWrongState, stateName());
    }
}

void CGNavDevRRDSM::processReorderTripDefinition()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDEnteringProcessReorderTripDefinitionStateCancel, stateName(), m_isCancelled);
    if (state() == STATE_WAITING_FOR_REORDER) {
        setState(STATE_CALCULATING);
        if (m_isCancelled == 1)
            cancelRealRoadDistance();
    } else if (state() == STATE_CANCELLING) {
        killRoute();
    }
}

void CGNavDevRRDSM::processReorderTripDefinitionError()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDEnteringProcessReorderTripDefinitionErrorState, stateName());
    if (state() == STATE_WAITING_FOR_REORDER || state() == STATE_CALCULATING || state() == STATE_CANCELLING)
        killRoute();
}

void CGNavDevRRDSM::processDistanceTimeInfoGet()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDEnteringProcessDistanceTimeInfoGetState, stateName());
    if (state() == STATE_CALCULATING) {
        CGNavDevRouteDistanceStatus *status = controller()->device().functions()->routeDistance();
        CGNavDevRouteDistance distance;
        distance.m_routeHandle = status->routeHandle().get();
        distance.m_segmentId = status->segmentId().get();
        distance.m_number = status->number().get();
        distance.m_distance = status->distance().get();
        distance.m_distanceUnit = status->distanceUnit().get();
        distance.m_time = status->time().get();
        distance.m_finalDistance = status->finalDistance().get();
        distance.m_finalDistanceUnit = status->finalDistanceUnit().get();
        distance.m_finalTime = status->finalTime().get();
        if (trace.isEnabled(64))
            trace.debug(s_rRDGetDistanceTimeInfo, distance.toString().c_str());
        controller()->setRRD_CalculatedInfo(distance);
        if (distance.m_number == m_count - 1)
            killRoute();
    }
    if (trace.isEnabled(64))
        trace.debug(s_rRDLeavingProcessDistanceTimeInfoGet);
}

const char *CGNavDevRRDSM::stateName() const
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
    case STATE_WAITING_FOR_TRIP:
        name = s_sWaitForTrip;
        break;
    case STATE_WAITING_FOR_REORDER:
        name = s_sWaitForReorder;
        break;
    case STATE_CALCULATING:
        name = s_sDistTimeActive;
        break;
    case STATE_CANCELLING:
        name = s_sCancelDistTime;
        break;
    case STATE_KILLING_ROUTE:
        name = s_sKillRoute;
        break;
    }
    return name;
}
