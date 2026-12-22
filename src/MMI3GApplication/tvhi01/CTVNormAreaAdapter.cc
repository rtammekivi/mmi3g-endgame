/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTVHI01Adapter.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78080");
extern const char msgNormArea[] __asm__("s_0994f268");
extern const char msgNormAreaStatus[] __asm__("s_0994f298");
extern const char msgNormAreaError[] __asm__("s_0994f2e4");
extern const char msgNormAreaUnhandled[] __asm__("s_0994f320");
extern const char msgSubList[] __asm__("s_0994f364");
extern const char msgSubListStatus[] __asm__("s_0994f398");
extern const char msgSubListError[] __asm__("s_0994f3dc");
extern const char msgSubListUnhandled[] __asm__("s_0994f420");
extern const char msgNormList[] __asm__("s_0994f46c");
extern const char msgNormListStatus[] __asm__("s_0994f49c");
extern const char msgNormListError[] __asm__("s_0994f4d8");
extern const char msgNormListUnhandled[] __asm__("s_0994f514");

class CTVNormAreaAdapter : public CTVHI01Adapter {
public:
    void processEventTVNormArea(CTVFuncEvent *event) __asm__("FUN_08fa9988");
    void processEventTVNormAreaSubList(CTVFuncEvent *event) __asm__("FUN_08fa9a68");
    void processEventTVNormList(CTVFuncEvent *event) __asm__("FUN_08fa9b34");

private:
    CTVByteProperty *m_normArea;
    CTVStreamProperty *m_normAreaSubList;
    CTVStreamProperty *m_normList;
};

void CTVNormAreaAdapter::processEventTVNormArea(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgNormArea);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgNormAreaStatus, m_normArea->m_value.value());
        m_stub->updateNormArea(m_normArea->m_value.value());
        m_stub->responseNormArea(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgNormAreaError);
        m_stub->responseNormArea(0);
        break;
    default:
        trace.error(msgNormAreaUnhandled, event->m_reason);
        break;
    }
}

void CTVNormAreaAdapter::processEventTVNormAreaSubList(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgSubList);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgSubListStatus);
        const CHBMessageStream &areas = m_normAreaSubList->m_value.value();
        m_stub->updateNormAreaSubList(areas);
        m_stub->responseNormAreaSubList(1);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgSubListError);
        m_stub->responseNormAreaSubList(0);
        break;
    default:
        trace.error(msgSubListUnhandled, event->m_reason);
        break;
    }
}

void CTVNormAreaAdapter::processEventTVNormList(CTVFuncEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(msgNormList);
    switch (event->m_reason) {
    case CTVFuncEvent::Status: {
        trace.info(msgNormListStatus);
        const CHBMessageStream &norms = m_normList->m_value.value();
        m_stub->updateNormList(norms);
        break;
    }
    case CTVFuncEvent::Error:
        trace.error(msgNormListError);
        break;
    default:
        trace.error(msgNormListUnhandled, event->m_reason);
        break;
    }
}
