/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGNavDevEventC1Ei=0x08d7b97c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRRDSM.h"

extern const char s_rRDRGCalculationActiveStoreAsPendingJob[] __asm__("s_0984989c");
extern const char s_rGCalculateActiveButRRDWasNotIdleDoubleCall[] __asm__("s_098498d0");
extern const char s_rRDStateIdleNoRGCalculationAvctiveStartGetList[] __asm__("s_0984990c");
extern const char s_rRDBusyStoreThisJobCancelCurrentJob[] __asm__("s_09849948");
extern const char s_rRDStopCalled[] __asm__("s_09849978");
extern const char s_rRDCancelSt[] __asm__("s_09849dd8");
extern const char s_rRDIdleNothingToCancel[] __asm__("s_09849df0");
extern const char s_rRDCancelAlreadyActiveNothingToDo[] __asm__("s_09849e10");
extern const char s_rRDCheckPendingStPendNumRoute[] __asm__("s_09849d78");
extern const char s_rRDStartNewTripForPendingJob[] __asm__("s_09849db0");
extern const CHBTraceInfo traceNavigationTopicRRD __asm__("d_09d0f7f4");

void CGNavDevRRDSM::startCalculation(const CNavRoute &route)
{
    CHBTrace trace(&traceNavigationTopicRRD);
    setActive(1);
    if (m_calculationState == CALCULATION_ACTIVE) {
        if (trace.isEnabled(64))
            trace.debug(s_rRDRGCalculationActiveStoreAsPendingJob);
        m_isPending = 1;
        m_route = route;
        if (state() != STATE_IDLE) {
            trace.warning(s_rGCalculateActiveButRRDWasNotIdleDoubleCall);
            cancel();
        }
    } else if (state() == STATE_IDLE) {
        if (trace.isEnabled(64))
            trace.debug(s_rRDStateIdleNoRGCalculationAvctiveStartGetList);
        requestTrip(route);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_rRDBusyStoreThisJobCancelCurrentJob);
        m_isPending = 1;
        m_route = route;
        cancel();
    }
}

void CGNavDevRRDSM::stopCalculation()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDStopCalled);
    m_isPending = 0;
    cancel();
}

void CGNavDevRRDSM::clear()
{
    setState(STATE_IDLE);
    m_routeHandle = -1;
    m_isCancelled = 0;
    m_count = 0;
    m_route = CNavRoute();
    m_isPending = 0;
    m_calculationState = 0;
    setActive(0);
}

void CGNavDevRRDSM::setActive(int isActive)
{
    controller()->setRRD_Active(isActive);
    CGNavDevEvent event(4);
    event.setActive(isActive);
    sendEvent(event);
}

void CGNavDevRRDSM::cancel()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDCancelSt, stateName());
    if (!m_isCancelled) {
        if (state() != STATE_IDLE) {
            m_isCancelled = 1;
            if (state() == STATE_CALCULATING)
                cancelRealRoadDistance();
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_rRDIdleNothingToCancel);
            setActive(0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_rRDCancelAlreadyActiveNothingToDo);
    }
}

void CGNavDevRRDSM::checkPending()
{
    CHBTrace trace(&traceNavigationTopicRRD);
    if (trace.isEnabled(64))
        trace.debug(s_rRDCheckPendingStPendNumRoute, stateName(), m_isPending, m_route.size(), m_route.toString().c_str());
    if (m_isPending == 1) {
        if (trace.isEnabled(64))
            trace.debug(s_rRDStartNewTripForPendingJob);
        requestTrip(m_route);
        m_isCancelled = 0;
        m_isPending = 0;
        setActive(1);
    } else {
        m_isCancelled = 0;
        setState(STATE_IDLE);
        setActive(0);
    }
}
