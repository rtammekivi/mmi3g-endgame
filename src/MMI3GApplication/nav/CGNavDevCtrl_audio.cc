/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGNavDevCtrl.h"

extern const char s_requestAFAMuteCalledOn[] __asm__("s_09843ec0");
extern const char s_warningIgnoredAFARequestAFAMute[] __asm__("s_09843ee0");
extern const char s_requestAFAAudioChannelAcknowledgeCalledApproved[] __asm__("s_09843e58");
extern const char s_warningIgnoredAFAAudioChannelAcknowledge[] __asm__("s_09843e90");
extern const char s_requestAFATriggerVoiceOutputCalledAnnouncement[] __asm__("s_09843e20");
extern const char s_warningIgnoredAFATriggerVoiceOutput[] __asm__("s_09843df8");
extern const char s_requestAFATriggerVoiceOutputExCalledRequestHandleCommandUtte[] __asm__("s_09843da0");
extern const CHBTraceInfo traceInterfaceSGNavAFAIn __asm__("d_09d0f6c8");

void CGNavDevCtrl::requestAFA_Mute(const int &isOn)
{
    CHBTrace trace(&traceInterfaceSGNavAFAIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestAFAMuteCalledOn, isOn);
    if (isReady() && m_audio)
        m_audio->mute(isOn);
    else
        trace.warning(s_warningIgnoredAFARequestAFAMute);
}

void CGNavDevCtrl::requestAFA_AudioChannelAcknowledge(const int &isApproved)
{
    CHBTrace trace(&traceInterfaceSGNavAFAIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestAFAAudioChannelAcknowledgeCalledApproved, isApproved);
    if (isReady() && m_audio)
        m_audio->acknowledgeAudioChannel(isApproved);
    else
        trace.warning(s_warningIgnoredAFAAudioChannelAcknowledge);
}

void CGNavDevCtrl::requestAFA_TriggerVoiceOutput(const CHBString &announcement, const unsigned short &priority)
{
    CHBTrace trace(&traceInterfaceSGNavAFAIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestAFATriggerVoiceOutputCalledAnnouncement, announcement.c_str());
    if (isReady() && m_audio)
        m_audio->triggerVoiceOutput(announcement, priority);
    else
        trace.warning(s_warningIgnoredAFATriggerVoiceOutput);
}

void CGNavDevCtrl::requestAFA_TriggerVoiceOutputEx(const unsigned short &requestHandle, const unsigned short &command, const CHBString &utterance)
{
    CHBTrace trace(&traceInterfaceSGNavAFAIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestAFATriggerVoiceOutputExCalledRequestHandleCommandUtte, requestHandle, command, utterance.c_str());
    if (isReady() && m_audio)
        m_audio->triggerVoiceOutput(requestHandle, command, utterance);
    else
        trace.warning(s_warningIgnoredAFATriggerVoiceOutput);
}
