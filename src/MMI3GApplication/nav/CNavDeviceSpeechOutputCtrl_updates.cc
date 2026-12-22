/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CNavDeviceSpeechOutputCtrl8onUpdateERK14SNCUpdateEvent=0x081bc6c0 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CNavDeviceSpeechOutputCtrl.h"

extern const CHBTraceInfo processEventTrace __asm__("d_09a75ee8");
extern const char unexpectedUpdateId[] __asm__("s_0940b720");

void CNavDeviceSpeechOutputCtrl::handleLanguage(const SNCUpdate &)
{
    CSNCNavSpeechOutputProxy *proxy = m_proxy;
    m_device.responseSpeech_Language(proxy->m_language, proxy->m_speaker);
    proxy = 0;
}

void CNavDeviceSpeechOutputCtrl::handleAvailableSpeakers(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseSpeech_AvailableSpeakers(handle, m_proxy->m_language, m_proxy->m_speakers);
}

void CNavDeviceSpeechOutputCtrl::handleOutputStarted(const SNCUpdate &)
{
    CSpeechOutputProperty &output = m_fblock->speechOutput();
    CMostHandle handle = m_proxy->m_handle;
    if (handle.target() != 32767) {
        output.setTarget(handle.target());
        output.send();
    }
}

void CNavDeviceSpeechOutputCtrl::handleOutputFinished(const SNCUpdate &)
{
    CSpeechOutputProperty &output = m_fblock->speechOutput();
    CMostHandle handle = m_proxy->m_handle;
    if (handle.target() != 32767) {
        output.setTarget(handle.target());
        output.sendResult();
    }
}

void CNavDeviceSpeechOutputCtrl::handleTestResult(const SNCUpdate &)
{
    CSpeechTestProperty &test = m_fblock->speechTest();
    CMostHandle handle = m_proxy->m_handle;
    int target = handle.target();
    if (test.setResult(m_proxy->m_testResult) && target != 32767) {
        test.setTarget(target);
        test.send();
    }
}

void CNavDeviceSpeechOutputCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    int target = handle.target();
    unsigned id = m_proxy->errorId();
    unsigned char code = m_proxy->errorCode();
    CMostPayload data;
    unsigned info = m_proxy->errorInfo();
    if ((int)info > 0) {
        data.reserve(4);
        data << info;
    }
    switch (id) {
    case 0x80000003:
        m_fblock->speechOutput().sendError(target, code, data);
        break;
    case 0x80000006:
        m_fblock->speechTest().sendError(target, code, data);
        break;
    }
}

void CNavDeviceSpeechOutputCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0xc0000000:
        updateLanguages(update);
        break;
    case 0xc0000001:
        updateVolume(update);
        break;
    case 0xc0000002:
        updateOutput(update);
        break;
    case 0x80000000:
        handleLanguage(update);
        break;
    case 0x80000001:
        handleAvailableSpeakers(update);
        break;
    case 0x80000002:
        handleStatus(update);
        break;
    case 0x80000003:
        handleOutputStarted(update);
        break;
    case 0x80000004:
        handleOutputFinished(update);
        break;
    case 0x80000006:
        handleTestResult(update);
        break;
    case 0x80000005:
        handleSendMOSTError(update);
        break;
    }
}
