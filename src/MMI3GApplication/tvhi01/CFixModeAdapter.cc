/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTVHI01Adapter.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d780b0");
extern const char msgFixMode[] __asm__("s_0994fad4");
extern const char msgFixModeStatus[] __asm__("s_0994fafc");
extern const char msgFixModeError[] __asm__("s_0994fb30");
extern const char msgFixModeUnhandled[] __asm__("s_0994fb68");

class CFixModeAdapter : public CTVHI01Adapter {
public:
    void processEventFixMode(CTVFuncEvent *event) __asm__("FUN_08faa3c4");

private:
    CTVFlagProperty *m_fixMode;
};

void CFixModeAdapter::processEventFixMode(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgFixMode);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgFixModeStatus, NTVHI01Conversion::isFixMode(m_fixMode->m_value.value()));
        int fixed = NTVHI01Conversion::isFixMode(m_fixMode->m_value.value());
        m_stub->updateFixMode(fixed);
        m_stub->responseFixMode(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgFixModeError);
        m_stub->responseFixMode(0);
        break;
    default:
        trace.error(msgFixModeUnhandled, event->m_reason);
        break;
    }
}
