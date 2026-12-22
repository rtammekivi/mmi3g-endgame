/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevAFASM.h"

extern const char s_receivedRGVoiceRequest[] __asm__("s_098416b0");
extern const char s_receivedRGVoiceAdviceEndOfSDeniedFromAudio[] __asm__("s_098416d0");
extern const char s_receivedRGVoiceAdviceEndOfSAcceptFromAudio[] __asm__("s_09841700");
extern const char s_receivedRGVoiceAdviceEndOfSRequestAFAFromNavi[] __asm__("s_09841730");
extern const char s_receivedRGVoiceAdviceEndOfSAbortAFAFromNavi[] __asm__("s_09841764");
extern const char s_receivedRGVoiceAdviceEndOfSRepeatAFAFromNavi[] __asm__("s_09841798");
extern const char s_receivedRGGuidanceModeEndOfSMuteAFAFromNavi[] __asm__("s_098417cc");
extern const char s_receivedSpeechTriggerVoiceOutputResultHandle[] __asm__("s_09841800");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_09841834");
extern const CHBTraceInfo traceNavigationTopicAFA __asm__("d_09d0f584");

void CGNavDevAFASM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (message.functionId() == 0x44d) {
        int flags = controller()->device().functions()->voiceRequest()->flags().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGVoiceRequest, flags);
        if ((flags & 128) > 0) {
            controller()->setAFA_RequestAudio(1);
            setState(STATE_REQUESTED_TO_AUDIO);
        } else {
            controller()->setAFA_RequestAudio(0);
            setState(STATE_IDLE);
        }
        if ((flags & 64) > 0)
            setSpeaking(1);
        else
        setSpeaking(0);
        return;
    }
    if (message.functionId() == 0x44c && state() == STATE_DENIED_FROM_AUDIO) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGVoiceAdviceEndOfSDeniedFromAudio);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x44c && state() == STATE_ACCEPTED_FROM_AUDIO) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGVoiceAdviceEndOfSAcceptFromAudio);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x44c && state() == STATE_REQUESTING_ANNOUNCEMENT) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGVoiceAdviceEndOfSRequestAFAFromNavi);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x44c && state() == STATE_ABORTING_ANNOUNCEMENT) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGVoiceAdviceEndOfSAbortAFAFromNavi);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x44c && state() == STATE_REPEATING_ANNOUNCEMENT) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGVoiceAdviceEndOfSRepeatAFAFromNavi);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0x477 && state() == STATE_MUTING_ANNOUNCEMENTS) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedRGGuidanceModeEndOfSMuteAFAFromNavi);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0xf4c && m_isVoiceOutputTriggered == 1) {
        unsigned short resultHandle = controller()->device().functions()->voiceOutput()->resultHandle().get();
        trace.info(s_receivedSpeechTriggerVoiceOutputResultHandle, resultHandle);
        setState(STATE_IDLE);
        controller()->responseAFA_TriggerVoiceOutputExResult(0, resultHandle);
        m_isVoiceOutputTriggered = 0;
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
