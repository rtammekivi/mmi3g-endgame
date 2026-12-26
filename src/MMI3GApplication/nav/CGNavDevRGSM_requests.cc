/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN13CGNavDevEventC1Ei=0x08d7b97c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_receivedStartGuidanceRoute[] __asm__("s_0983f424");
extern const char s_mPendingRoute[] __asm__("s_0983f448");
extern const char s_noRRDActiveStartingGuidance[] __asm__("s_0983f45c");
extern const char s_rRDActiveWaitForRRDToBecomeInactive[] __asm__("s_0983f480");
extern const char s_receivedStopGuidance[] __asm__("s_0983f4ac");
extern const char s_receivedRestartGuidanceAfterReboot[] __asm__("s_0983f4c4");
extern const char s_handleMPendingRoute[] __asm__("s_0983f4e8");
extern const char s_startWithNewTripCauseHandleIsInvalid[] __asm__("s_0983f504");
extern const char s_receivedRestartGuidanceHandle[] __asm__("s_0983f534");
extern const char s_receivedSetStartPositionLd[] __asm__("s_0983f55c");
extern const char s_receivedSetBlockFor[] __asm__("s_0983f59c");
extern const char s_receivedSetBlockFromToFlags0x[] __asm__("s_0983f5b8");
extern const char s_receivedClearBlock[] __asm__("s_0983f5e4");
extern const char s_receivedClearBlockSegId[] __asm__("s_0983f5f8");
extern const char s_receivedGDTDeleteVectorsize[] __asm__("s_0983f618");
extern const char s_receivedGDTVisibilitySegIdMode[] __asm__("s_0983f63c");
extern const char s_receivedGDTImport[] __asm__("s_0983f668");
extern const CHBTraceInfo traceNavigationTopicRG __asm__("d_09d0f510");

void CGNavDevRGSM::startGuidance(const CNavRoute &route)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedStartGuidanceRoute, route.toString().c_str());
    m_pendingRoute = route;
    if (trace.isEnabled(64))
        trace.debug(s_mPendingRoute, m_pendingRoute.toString().c_str());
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

void CGNavDevRGSM::stopGuidance()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedStopGuidance);
    if (state() == STATE_GUIDANCE_RUNNING) {
        requestStopGuidance();
        setState(STATE_STOPPING_GUIDANCE);
    } else if (m_guidanceState == GUIDANCE_CALCULATING) {
        m_isStopPending = 1;
    }
}

void CGNavDevRGSM::restartGuidanceAfterReboot(const CNavRoute &route, const int &routeHandle)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRestartGuidanceAfterReboot);
    m_pendingRoute = route;
    m_routeHandle = routeHandle;
    if (trace.isEnabled(64))
        trace.debug(s_handleMPendingRoute, m_routeHandle, m_pendingRoute.toString().c_str());
    unsigned handle = m_routeHandle;
    if (handle != 0) {
        m_isRestartedAfterReboot = 1;
        requestStartGuidance();
        setState(STATE_STARTING_GUIDANCE);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_startWithNewTripCauseHandleIsInvalid);
        requestNewTrip(m_pendingRoute);
        setState(STATE_CREATING_TRIP);
        controller()->responseRG_RestartRouteGuidanceAfterRebootResult(handle, 1);
    }
}

void CGNavDevRGSM::restartGuidance(const int &routeHandle)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRestartGuidanceHandle, routeHandle);
    if (state() == STATE_GUIDANCE_STOPPED || m_isDestinationReached == 1) {
        m_routeHandle = routeHandle;
        requestStartGuidance();
        setState(STATE_STARTING_GUIDANCE);
    }
}

void CGNavDevRGSM::setStartPosition(const CNavLocation &location)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedSetStartPositionLd, location.toString().c_str());
    m_hasStartPosition = 1;
    m_startPosition = location;
}

void CGNavDevRGSM::setBlock(int length)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedSetBlockFor, length);
    requestBlock(length);
    m_isBlocked = 1;
}

void CGNavDevRGSM::setBlock(const CGSegmentId &from, const CGSegmentId &to, const int &flags)
{
    CHBTrace trace(&traceNavigationTopicRG);
    CHBString fromText;
    CHBString toText;
    fromText = from.toString(fromText);
    toText = to.toString(toText);
    if (trace.isEnabled(64))
        trace.debug(s_receivedSetBlockFromToFlags0x, fromText.c_str(), toText.c_str(), flags);
    requestBlock(from, to, flags);
    m_isBlocked = 1;
}

void CGNavDevRGSM::clearBlock()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedClearBlock);
    requestBlock(0);
    m_isBlocked = 1;
}

void CGNavDevRGSM::clearBlock(const CGSegmentId &segmentId)
{
    CHBTrace trace(&traceNavigationTopicRG);
    CHBString text;
    text = segmentId.toString(text);
    if (trace.isEnabled(64))
        trace.debug(s_receivedClearBlockSegId, text.c_str());
    requestUnblock(segmentId, 0);
    m_isBlocked = 1;
}

void CGNavDevRGSM::deleteTours(const CGNavDevIntList &handles)
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedGDTDeleteVectorsize, handles.count());
    observe(0xfb9, 1);
    controller()->device().requests().deleteTours(handles);
}

void CGNavDevRGSM::setTourVisibility(const CGNavDevSegmentId &segmentId, const unsigned &visibility)
{
    CHBTrace trace(&traceNavigationTopicRG);
    CGSegmentId id;
    navSegmentId(id, segmentId);
    if (trace.isEnabled(64))
        trace.debug(s_receivedGDTVisibilitySegIdMode, segmentId.toString().c_str(), visibility);
    observe(0xfba, 1);
    controller()->device().requests().setTourVisibility(id, visibility);
}

void CGNavDevRGSM::importTours()
{
    CHBTrace trace(&traceNavigationTopicRG);
    if (trace.isEnabled(64))
        trace.debug(s_receivedGDTImport);
    observe(0xfb8, 1);
    CGNavDevImportTours *request = controller()->device().functions()->importTours();
    request->prepare();
    request->send();
}
