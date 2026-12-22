/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CGGeneralLogDevCtrl.h"

extern const char msgStartError[] __asm__("s_0951a368");
extern const char msgStartUnexpected[] __asm__("s_0951a300");
extern const char msgStartCorrupt[] __asm__("s_0951a330");

int appendHex(const CHBMessageStream &data, CHBString &text) __asm__("FUN_0807d6fc");

inline int verify(int condition, int line)
{
    if (!condition)
        hbAssertFailed(line, sourceFileLogDevCtrl);
    return condition;
}

void CGGeneralLogDevCtrl::processStartError(CLogDevEvent *event)
{
    CHBTrace trace(&traceLogDevCtrl);
    if (verify(m_startProcedure->isErrorReceived(), 698) && m_startRequest) {
        CHBMessageStream data = m_startProcedure->errorData();
        CHBString text;
        appendHex(data, text);
        trace.warning(msgStartError, m_startProcedure->errorCode(), text.c_str());
        m_startProcedure->clearError();
        if (m_listener)
            m_listener->startProcedureError(m_startRequest->m_sourceFBlock, m_startRequest->m_sourceInstance, m_fblockKey >> 8, m_fblockKey,
                m_startProcedure->errorCode(), data);
        if (m_retries <= m_maxRetries && m_startProcedure->errorCode() == ERROR_DTCP_FUNCTION_SPECIFIC) {
            if (m_retryInterval)
                m_timers.startTimer(TIMER_DTCP_START, m_retryInterval);
            else
                raiseStartProcedure(m_startRequest->m_sourceFBlock, m_startRequest->m_sourceInstance);
        } else {
            m_timers.stopTimer(TIMER_DTCP_START_RESULT);
            if (m_listener) {
                unsigned short source = m_startRequest->source();
                delete m_startRequest;
                m_startRequest = 0;
                m_listener->startProcedureResult(m_fblockKey, source, m_startProcedure->errorCode() == ERROR_DTCP_BUSY ? DTCP_RESULT_BUSY : DTCP_RESULT_FAILED);
            } else {
                trace.warning(msgStartUnexpected);
            }
        }
    } else {
        trace.warning(msgStartCorrupt);
    }
}
