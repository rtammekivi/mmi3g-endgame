/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_contnuePossiblyDelayedStartGuidanceMPendingRoute[] __asm__("s_0983f814");
extern const char s_sendingRGStartGuidanceRouteHandle[] __asm__("s_0983f850");
extern const char s_sendingRGStopGuidanceRouteHandle[] __asm__("s_0983f87c");
extern const char s_sendingRouteKillingRouteRouteHandle[] __asm__("s_0983f8a4");
extern const char s_cGNavDevRGSMCpp[] __asm__("s_0983f410");
extern const char s_callingDetailGetWithLD[] __asm__("s_0983f8d0");
extern const char s_callingRPDeviationCalculateJamAheadMRouteHandle0SetTo1[] __asm__("s_0983f8f0");
extern const char s_callingRPDeviationCalculateJamAheadRouteHandleLength[] __asm__("s_0983f934");
extern const char s_callingRPDeviationCalculateUnblockAllRouteHandle[] __asm__("s_0983f978");
extern const char s_callingRequestRPDeviationCalculateWithHRInfo[] __asm__("s_0983f9b0");
extern const char s_callingRPDeviationCalculateWithHRInfoMRouteHandle0SetTo1[] __asm__("s_0983f9e0");
extern const char s_requestRPDeviationCalculateWithHRInfoUseJustStartSegment[] __asm__("s_0983fa24");
extern const char s_requestRPDeviationCalculateWithHRInfoUseStartAndEndSegment[] __asm__("s_0983fa64");
extern const char s_callingRequestRPDeviationCalculateWithHRInfoForClearing[] __asm__("s_0983faa8");
extern const char s_callingRPDeviationCalculateWithHRInfoForClearingMRouteHandle[] __asm__("s_0983fae4");
extern const CHBTraceInfo traceNavigationTopicRG __asm__("d_09d0f510");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGNavDevRGSM::continueStartGuidance()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_contnuePossiblyDelayedStartGuidanceMPendingRoute, m_pendingRoute.toString().c_str());
    setGuidanceState(GUIDANCE_CALCULATING);
    switch (state()) {
    case STATE_GUIDANCE_RUNNING:
    case STATE_STOPPING_GUIDANCE:
        requestStopGuidance();
        setState(STATE_STOPPING_ROUTE);
        break;
    default:
        requestKillRoute();
        setState(STATE_KILLING_ROUTE);
        break;
    }
}

void CGNavDevRGSM::requestStartGuidance()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRGStartGuidanceRouteHandle, m_routeHandle);
    setGuidanceState(GUIDANCE_CALCULATING);
    observe(0x274, 1);
    CGNavDevStartGuidance *request = controller()->device().functions()->startGuidance();
    if (m_routeHandle != 0)
        request->setRouteHandle(m_routeHandle);
    else
        request->setRouteHandle(1);
    request->prepare();
    request->send();
}

void CGNavDevRGSM::requestStopGuidance()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRGStopGuidanceRouteHandle, m_routeHandle);
    observe(0x275, 1);
    CGNavDevStopGuidance *request = controller()->device().functions()->stopGuidance();
    request->clear();
    request->prepare();
    request->send();
    setState(STATE_STOPPING_GUIDANCE);
}

void CGNavDevRGSM::requestKillRoute()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_sendingRouteKillingRouteRouteHandle, m_routeHandle);
    observe(0x263, 1);
    CGNavDevKillRoute *request = controller()->device().functions()->killRoute();
    if (m_routeHandle != 0)
        request->setRouteHandle(m_routeHandle);
    else
        request->setRouteHandle(1);
    request->prepare();
    request->send();
}

void CGNavDevRGSM::requestDetails()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (!m_hasStartPosition)
        hbAssertFailed(1585, s_cGNavDevRGSMCpp);
    if (trace.isEnabled(64))
        trace.debug(s_callingDetailGetWithLD, m_startPosition.toString().c_str());
    m_detailGet.setLocation(m_startPosition);
    controller()->enqueueCommand(m_detailGet, 0);
}

void CGNavDevRGSM::requestBlock(int length)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (m_routeHandle == 0) {
        trace.warning(s_callingRPDeviationCalculateJamAheadMRouteHandle0SetTo1);
        m_routeHandle = 1;
    }
    if (length > 0) {
        if (trace.isEnabled(64))
            trace.debug(s_callingRPDeviationCalculateJamAheadRouteHandleLength, m_routeHandle, length);
        observe(0x466, 1);
        controller()->device().requests().blockAhead(m_routeHandle, length / 10);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_callingRPDeviationCalculateUnblockAllRouteHandle, m_routeHandle);
        observe(0x466, 1);
        controller()->device().requests().unblockAll(m_routeHandle);
    }
}

void CGNavDevRGSM::requestBlock(const CGSegmentId &from, const CGSegmentId &to, const int &flags)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_callingRequestRPDeviationCalculateWithHRInfo);
    if (m_routeHandle == 0) {
        trace.warning(s_callingRPDeviationCalculateWithHRInfoMRouteHandle0SetTo1);
        m_routeHandle = 1;
    }
    observe(0x466, 1);
    if (from == to) {
        if (trace.isEnabled(64))
            trace.debug(s_requestRPDeviationCalculateWithHRInfoUseJustStartSegment);
        controller()->device().requests().blockSegment(m_routeHandle, 1, flags, from);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_requestRPDeviationCalculateWithHRInfoUseStartAndEndSegment);
        controller()->device().requests().blockSegments(m_routeHandle, 1, flags, from, to);
    }
}

void CGNavDevRGSM::requestUnblock(const CGSegmentId &segmentId, const int &flags)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_callingRequestRPDeviationCalculateWithHRInfoForClearing);
    if (m_routeHandle == 0) {
        trace.warning(s_callingRPDeviationCalculateWithHRInfoForClearingMRouteHandle);
        m_routeHandle = 1;
    }
    observe(0x466, 1);
    controller()->device().requests().blockSegment(m_routeHandle, 0, flags, segmentId);
}
