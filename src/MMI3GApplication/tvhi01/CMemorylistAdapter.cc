/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTVHI01Adapter.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78020");
extern const char msgAutostore[] __asm__("s_0994de00");
extern const char msgAutostoreResult[] __asm__("s_0994de2c");
extern const char msgAutostoreProcessing[] __asm__("s_0994de6c");
extern const char msgAutostoreError[] __asm__("s_0994deac");
extern const char msgAutostoreUnhandled[] __asm__("s_0994def8");

class CTVAutostoreMethod : public CTVMethod {
public:
    CTVByteParameter m_mode;
    CTVFlagParameter m_success;
};

class CMemorylistAdapter : public CTVHI01Adapter {
public:
    void processEventAutostore(CTVFuncEvent *event) __asm__("FUN_08fa733c");

private:
    CTVAutostoreMethod *m_autostore;
};

void CMemorylistAdapter::processEventAutostore(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgAutostore);
    switch (event->m_reason) {
    case CTVFuncEvent::Result:
        trace.info(msgAutostoreResult, m_autostore->m_success.value());
        if (m_autostore->m_success.value())
            m_stub->responseAutostore(1);
        else
            m_stub->responseAutostore(0);
        m_stub->updateAutostoreActive(0);
        break;
    case CTVFuncEvent::Processing:
        trace.info(msgAutostoreProcessing);
        break;
    case CTVFuncEvent::Error:
        trace.error(msgAutostoreError, m_autostore->errorCode());
        m_stub->responseAutostore(0);
        m_stub->updateAutostoreActive(0);
        if (m_autostore->errorCode() == 67)
            m_stub->rejectAutostore(1);
        break;
    default:
        trace.error(msgAutostoreUnhandled);
        m_stub->updateAutostoreActive(0);
        break;
    }
}
