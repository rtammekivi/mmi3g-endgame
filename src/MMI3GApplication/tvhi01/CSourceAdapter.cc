/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTVHI01Adapter.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78068");
extern const char msgSwitchResult[] __asm__("s_0994ee8c");
extern const char msgSwitchProcessing[] __asm__("s_0994eec0");
extern const char msgSwitchError[] __asm__("s_0994ef00");
extern const char msgSwitchUnhandled[] __asm__("s_0994ef48");
extern const char msgSourceStatus[] __asm__("s_0994ef88");
extern const char msgSourceError[] __asm__("s_0994efb8");
extern const char msgSourceUnhandled[] __asm__("s_0994efec");
extern const char msgAudioFormatStatus[] __asm__("s_0994f028");
extern const char msgAudioFormatError[] __asm__("s_0994f06c");
extern const char msgAudioFormatUnhandled[] __asm__("s_0994f0a8");
extern const char msgAVNormStatus[] __asm__("s_0994f0ec");

class CTVSwitchSourceMethod : public CTVMethod {
public:
    CTVByteParameter m_source;
};

class CSourceAdapter : public CTVHI01Adapter {
public:
    void processEventSwitchSource(CTVFuncEvent *event) __asm__("FUN_08fa9318");
    void processEventSource(CTVFuncEvent *event) __asm__("FUN_08fa9404");
    void processEventAudioFormatTV(CTVFuncEvent *event) __asm__("FUN_08fa94d0");
    void processEventAVNorm(CTVFuncEvent *event) __asm__("FUN_08fa959c");

private:
    CTVSwitchSourceMethod *m_switchSource;
    CTVByteProperty *m_source;
    CTVByteProperty *m_audioFormat;
    CTVByteProperty *m_avNorm;
};

void CSourceAdapter::processEventSwitchSource(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Result:
        trace.info(msgSwitchResult, m_switchSource->m_source.value());
        break;
    case CTVFuncEvent::Processing:
        trace.info(msgSwitchProcessing);
        break;
    case CTVFuncEvent::Error:
        trace.error(msgSwitchError, m_switchSource->errorCode());
        m_stub->responseSource(0);
        if (m_switchSource->errorCode() == 67)
            m_stub->rejectSource(1);
        break;
    default:
        trace.error(msgSwitchUnhandled, event->m_reason);
        break;
    }
}

void CSourceAdapter::processEventSource(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgSourceStatus, m_source->m_value.value());
        unsigned char source = m_source->m_value.value();
        m_stub->updateSource(source);
        m_stub->responseSource(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgSourceError);
        m_stub->responseSource(0);
        break;
    default:
        trace.error(msgSourceUnhandled, event->m_reason);
        break;
    }
}

void CSourceAdapter::processEventAudioFormatTV(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgAudioFormatStatus, m_audioFormat->m_value.value());
        unsigned char format = m_audioFormat->m_value.value();
        m_stub->updateAudioFormat(format);
        m_stub->responseAudioFormat(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgAudioFormatError);
        m_stub->responseAudioFormat(0);
        break;
    default:
        trace.error(msgAudioFormatUnhandled, event->m_reason);
        break;
    }
}

void CSourceAdapter::processEventAVNorm(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgAVNormStatus, m_avNorm->m_value.value());
        int norm = NTVHI01Conversion::convertMOAVNormToSGTVStandard(m_avNorm->m_value.value());
        m_stub->updateAVNorm(norm);
        m_stub->responseAVNorm(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgAudioFormatError);
        m_stub->responseAVNorm(0);
        break;
    default:
        trace.error(msgAudioFormatUnhandled, event->m_reason);
        break;
    }
}
