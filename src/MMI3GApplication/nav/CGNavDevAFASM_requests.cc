/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGNavDevCtrl.h"
#include "CGNavDevAFASM.h"

extern const char s_enteringStartAFAApproved[] __asm__("s_0984153c");
extern const char s_enteringAbortAFA[] __asm__("s_0984155c");
extern const char s_enteringRepeatAFA[] __asm__("s_09841570");
extern const char s_enteringMuteAFAsOn[] __asm__("s_09841584");
extern const char s_enteringTriggerVoiceOutput[] __asm__("s_098415a0");
extern const char s_enteringTriggerVoiceOutputHandleCmdUterance[] __asm__("s_098415c4");
extern const CHBTraceInfo traceNavigationTopicAFA __asm__("d_09d0f584");

void CGNavDevAFASM::start(int isApproved)
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (trace.isEnabled(64))
        trace.debug(s_enteringStartAFAApproved, isApproved);
    observe(0x44c, 1);
    CGNavDevVoiceAdvice *request = controller()->device().functions()->voiceAdvice();
    if (isApproved) {
        request->setAdvice(1);
        setState(STATE_ACCEPTED_FROM_AUDIO);
    } else {
        request->setAdvice(2);
        setState(STATE_DENIED_FROM_AUDIO);
    }
    request->prepare();
    request->send();
}

void CGNavDevAFASM::abort()
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (trace.isEnabled(64))
        trace.debug(s_enteringAbortAFA);
    if (state() == STATE_REQUESTED_TO_AUDIO) {
        start(0);
    } else if (isSpeaking() == 1 || state() == STATE_REQUESTING_ANNOUNCEMENT) {
        observe(0x44c, 1);
        setState(STATE_ABORTING_ANNOUNCEMENT);
        CGNavDevVoiceAdvice *request = controller()->device().functions()->voiceAdvice();
        request->clear();
        request->prepare();
        request->send();
    }
}

void CGNavDevAFASM::repeat()
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRepeatAFA);
    observe(0x44c, 1);
    setState(STATE_REPEATING_ANNOUNCEMENT);
    CGNavDevVoiceAdvice *request = controller()->device().functions()->voiceAdvice();
    request->setAdvice(3);
    request->prepare();
    request->send();
}

void CGNavDevAFASM::mute(int isOn)
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (trace.isEnabled(64))
        trace.debug(s_enteringMuteAFAsOn, isOn);
    observe(0x477, 1);
    setState(STATE_MUTING_ANNOUNCEMENTS);
    CGNavDevGuidanceMode *request = controller()->device().functions()->guidanceMode();
    setMuted(isOn);
    if (isOn)
        request->setMode(64);
    else
    request->setMode(192);
    request->prepare();
    request->sendWithMode(0);
}

void CGNavDevAFASM::triggerVoiceOutput(const CHBString &announcement, const unsigned short &priority)
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (trace.isEnabled(64))
        trace.debug(s_enteringTriggerVoiceOutput, announcement.c_str());
    observe(0xf4c, 1);
    m_isVoiceOutputTriggered = 1;
    CGNavDevVoiceOutput *request = controller()->device().functions()->voiceOutput();
    request->setHandle(0);
    request->setCommand(priority);
    request->setUtterance(announcement);
    request->prepare();
    request->send();
}

void CGNavDevAFASM::triggerVoiceOutput(const unsigned short &requestHandle, const unsigned short &command, const CHBString &utterance)
{
    CHBTrace trace(&traceNavigationTopicAFA);
    if (trace.isEnabled(64))
        trace.debug(s_enteringTriggerVoiceOutputHandleCmdUterance, requestHandle, command, utterance.c_str());
    observe(0xf4c, 1);
    m_isVoiceOutputTriggered = 1;
    CGNavDevVoiceOutput *request = controller()->device().functions()->voiceOutput();
    request->setHandle(requestHandle);
    request->setCommand(command);
    request->setUtterance(utterance);
    request->prepare();
    request->send();
}

int CGNavDevVoiceOutput::setUtterance(const CHBString &utterance)
{
    int isChanged = m_utterance.setValueString(utterance);
    if (!m_fields.isMarked(2) && isChanged)
        m_fields.mark(2);
    return isChanged;
}
