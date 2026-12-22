/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavDevTextListC1Ev=0x080642b0 _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN17CGNavDevSegmentIdC1Ev=0x083397bc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_errorReceivedErrorInRouteNewTripStopStartingOfRouteGuidanceR[] __asm__("s_0983fd2c");
extern const char s_errorReceivedErrorInRGStartGuidanceStopStartingOfRouteGuidan[] __asm__("s_0983fd80");
extern const char s_receivedErrorInRPDeviationCalculate[] __asm__("s_0983fdd8");
extern const char s_warnUnexpectedRPDeviationCalculateError[] __asm__("s_0983fe00");
extern const char s_receivedErrorInGDTDelete[] __asm__("s_0983fe30");
extern const char s_receivedErrorInGDTVisibility[] __asm__("s_0983fe50");
extern const char s_receivedErrorInGDTImport[] __asm__("s_0983fe74");
extern const char s_receivedErrorInRouteChangeRouteOptions[] __asm__("s_0983fe94");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_0983fec0");
extern const CHBTraceInfo traceNavigationTopicRG __asm__("d_09d0f510");

void CGNavDevRGSM::processError(const CGNavDevMessage &message)
{
    if (message.functionId() == 0x260 && state() == STATE_CREATING_TRIP) {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.error(s_errorReceivedErrorInRouteNewTripStopStartingOfRouteGuidanceR, m_pendingRoute.toString().c_str());
        m_routeHandle = 0;
        m_isRouteValid = 0;
        setGuidanceState(GUIDANCE_FAILED);
        setState(STATE_IDLE);
    } else if (message.functionId() == 0x274 && state() == STATE_STARTING_GUIDANCE) {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.error(s_errorReceivedErrorInRGStartGuidanceStopStartingOfRouteGuidan, m_pendingRoute.toString().c_str());
        m_routeHandle = 0;
        m_isRouteValid = 0;
        setGuidanceState(GUIDANCE_FAILED);
        setState(STATE_IDLE);
    } else if (message.functionId() == 0x466) {
        CHBTrace trace(&traceNavigationTopicRG);
        if (m_isBlocked == 1) {
            trace.warning(s_receivedErrorInRPDeviationCalculate);
            m_isBlocked = 0;
            controller()->responseRG_BlockRouteAccepted(0);
        } else {
            trace.warning(s_warnUnexpectedRPDeviationCalculateError);
        }
    } else if (message.functionId() == 0xfb9) {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.warning(s_receivedErrorInGDTDelete);
        controller()->responseGDT_DeleteResult(2, CGNavDevTextList());
    } else if (message.functionId() == 0xfba) {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.warning(s_receivedErrorInGDTVisibility);
        controller()->responseGDT_VisibilityResult(2, CGNavDevSegmentId());
    } else if (message.functionId() == 0xfb8) {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.warning(s_receivedErrorInGDTImport);
        CHBString name;
        controller()->responseGDT_ImportResult(2, 0, name);
    } else if (message.functionId() == 0xf60) {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.warning(s_receivedErrorInRouteChangeRouteOptions);
        controller()->responseRG_ChangeRouteOptionsResult(2, 0);
    } else {
        CHBTrace trace(&traceNavigationTopicRG);
        trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
    }
}
