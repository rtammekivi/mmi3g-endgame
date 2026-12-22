/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN23CHBLogFuncMethodTrigger21canCreateSTARTMessageEv=0x08c66234 _ZN23CHBLogFuncMethodTrigger27canCreateSTARTRESULTMessageEv=0x08c66304 _ZN23CHBLogFuncMethodTrigger21canCreateABORTMessageEv=0x08c663f4 _ZN23CHBLogFuncMethodTrigger14writeAckParamsEtP16CHBMessageStreami=0x08c664ac _ZN23CHBLogFuncMethodTrigger17readRESULTMessageEP16CHBMessageStream=0x08c6653c _ZN23CHBLogFuncMethodTrigger20readRESULTACKMessageEP16CHBMessageStream=0x08c665cc */
#include "CHBLogFuncMethodTrigger.h"
#include "CHBParaTag.h"

extern const CHBTraceInfo traceWriteAckParams __asm__("d_09d0aa38");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0aa44");
extern const char msgWriteHandleError[] __asm__("s_09803cc8");
extern const char msgReadHandleError[] __asm__("s_09803ce4");

enum {
    EVENT_RESULTACK = 2,
    EVENT_RESULT = 7
};

int CHBLogFuncMethodTrigger::canCreateSTARTMessage()
{
    int result = 0;
    if (supports(SUPPORTS_START)) {
        if (m_startMask.count() > 0)
            result = 1;
    }
    return result;
}

int CHBLogFuncMethodTrigger::canCreateSTARTRESULTMessage()
{
    int result = 0;
    if (supports(SUPPORTS_STARTRESULT))
        result = m_startMask.count() > 0 && m_resultMask.count() > 0;
    return result;
}

int CHBLogFuncMethodTrigger::canCreateABORTMessage()
{
    int result = 0;
    if (m_abortRequested && supports(SUPPORTS_ABORT))
        result = 1;
    return result;
}

void CHBLogFuncMethodTrigger::writeAckParams(unsigned short senderHandle, CHBMessageStream *stream, int opType)
{
    CHBTrace trace(&traceWriteAckParams);
    CHBParaTag handle(0);
    int written = handle.setCurrentValue(senderHandle);
    written = written && handle.write(stream);
    if (!written)
        trace.error(msgWriteHandleError);
}

void CHBLogFuncMethodTrigger::readRESULTMessage(CHBMessageStream *stream)
{
    if (supports(SUPPORTS_RESULT)) {
        CHBLogFuncEvent event(EVENT_RESULT);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        notify(&event);
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_RESULT);
    }
}

void CHBLogFuncMethodTrigger::readRESULTACKMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadResultAck);
    CHBParaTag handle(0);
    if (!handle.read(stream, 0)) {
        trace.error(msgReadHandleError);
        return;
    }
    unsigned short senderHandle = handle.currentValue();
    if (supports(SUPPORTS_RESULTACK)) {
        CHBLogFuncEvent event(EVENT_RESULTACK);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = senderHandle;
        notify(&event);
        setSessionState(senderHandle, SESSION_FINISHED);
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_RESULT);
        setSessionState(senderHandle, SESSION_FAILED);
    }
}
