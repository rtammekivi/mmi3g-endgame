/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CNavDeviceSpeechOutputCtrl12processEventERK10CMostEvent=0x081bc370 _ZN18CNavSpeechLanguageC1Ev=0x08e3bfb4 _ZN18CNavSpeechLanguageD1Ev=0x08e3c004 */
#include "CNavDeviceSpeechOutputCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75edc");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75ee8");
extern const char unexpectedNotification[] __asm__("s_0940b5ac");
extern const char unexpectedGet[] __asm__("s_0940b608");
extern const char unexpectedSet[] __asm__("s_0940b650");
extern const char unexpectedReasonFunction[] __asm__("s_0940b698");
extern const char unexpectedReason[] __asm__("s_0940b6e0");

void CNavDeviceSpeechOutputCtrl::onNotification(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    if (message.m_functionId == 0x44a) {
        CSpeechSpeakersProperty &speakers = m_fblock->speechSpeakers();
        switch (event.m_message.m_opType) {
        case 17:
            speakers.addClient(message.m_sender);
            break;
        case 18:
            speakers.removeClient(message.m_sender);
            break;
        }
    } else {
        trace.info(unexpectedNotification, message.m_functionId);
    }
}

void CNavDeviceSpeechOutputCtrl::getAvailableSpeakers(const CMostHandle &handle)
{
    CNavSpeechLanguage language;
    if (m_device.requestLanguage(language))
        m_proxy->setLanguage(handle, language);
}

void CNavDeviceSpeechOutputCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    int reason = event.m_message.m_opType;
    if (reason == 1) {
        if (event.m_message.m_functionId == 0x44a)
            getAvailableSpeakers(handle);
        else
            trace.info(unexpectedGet, event.m_message.m_functionId);
    } else if (reason == 0) {
        switch (event.m_message.m_functionId) {
        case 0x449:
            setLanguage();
            break;
        case 0x44b:
            setSpeaker();
            break;
        default:
            trace.info(unexpectedSet, event.m_message.m_functionId);
            break;
        }
    } else {
        switch (event.m_message.m_functionId) {
        case 0x44c:
            if (reason == 8)
                startOutput(handle);
            else
                abortOutput();
            break;
        case 0xf4c:
            if (reason == 8)
                startTest(handle);
            break;
        default:
            trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
            break;
        }
    }
}

void CNavDeviceSpeechOutputCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    int reason = event.m_message.m_opType;
    switch (reason) {
    case 12:
        onConnected();
        break;
    case 13:
        onDisconnected();
        break;
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
    case 16:
        onCommand(event);
        break;
    case 17:
    case 18:
        onNotification(event);
        break;
    default:
        trace.warning(unexpectedReason, reason);
        break;
    case 14:
        break;
    }
}
