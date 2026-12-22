/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN19CGGeneralLogDevCtrl12processEventEP12CLogDevEvent=0x0843e2ec */
#include "CGGeneralLogDevCtrl.h"

extern const char msgStatus[] __asm__("s_0951a43c");
extern const char msgError[] __asm__("s_0951a4d8");
extern const char msgUnexpectedError[] __asm__("s_0951a524");
extern const char msgUnexpectedResult[] __asm__("s_0951a488");
extern const char msgConnected[] __asm__("s_0951a3a8");
extern const char msgDisconnected[] __asm__("s_0951a3f8");
extern const char msgInternalError[] __asm__("s_0951a574");
extern const char msgUnexpectedReason[] __asm__("s_0951a5d0");

enum {
    LOGDEV_STATUS = 1,
    LOGDEV_ERROR = 4,
    LOGDEV_NOTIFICATION = 6,
    LOGDEV_RESULT,
    LOGDEV_PROCESSING,
    LOGDEV_CONNECTED = 11,
    LOGDEV_DISCONNECTED,
    LOGDEV_NOTIFICATION_REMOVED,
    LOGDEV_ERROR_INTERNAL
};

void CGGeneralLogDevCtrl::processEvent(CLogDevEvent *const event)
{
    CHBTrace trace(&traceLogDevCtrl);
    switch (event->m_reason) {
    case LOGDEV_CONNECTED:
        trace.info(msgConnected, m_fblockKey, m_logDev->m_nodeId);
        if (m_listener)
            m_listener->connected(m_fblockKey);
        break;
    case LOGDEV_DISCONNECTED:
        trace.info(msgDisconnected, m_fblockKey);
        if (m_startRequest) {
            delete m_startRequest;
            m_startRequest = 0;
        }
        if (m_contentKeyRequest) {
            delete m_contentKeyRequest;
            m_contentKeyRequest = 0;
        }
        if (m_listener)
            m_listener->disconnected(m_fblockKey);
        break;
    case LOGDEV_STATUS:
        trace.info(msgStatus, event->m_fblockKey, event->m_functionId);
        if (event->m_functionId == FUNCTION_DTCP_STATUS)
            processStatus(event);
        break;
    case LOGDEV_RESULT:
        if (event->m_functionId == FUNCTION_DTCP_START_PROCESS)
            processStartResult(event);
        else if (event->m_functionId == FUNCTION_DTCP_CONTENT_KEY_PROCESS)
            processContentKeyResult(event);
        else
            trace.warning(msgUnexpectedResult, event->m_fblockKey, event->m_functionId);
        break;
    case LOGDEV_PROCESSING:
        if (event->m_functionId == FUNCTION_DTCP_START_PROCESS)
            processStartProcessing();
        else if (event->m_functionId == FUNCTION_DTCP_CONTENT_KEY_PROCESS)
            processContentKeyProcessing();
        else
            trace.warning(msgUnexpectedResult, event->m_fblockKey, event->m_functionId);
        break;
    case LOGDEV_ERROR:
        trace.warning(msgError, event->m_fblockKey, event->m_functionId);
        if (event->m_functionId == FUNCTION_DTCP_START_PROCESS)
            processStartError(event);
        else if (event->m_functionId == FUNCTION_DTCP_CONTENT_KEY_PROCESS)
            processContentKeyError(event);
        else
            trace.warning(msgUnexpectedError, event->m_fblockKey, event->m_functionId);
        break;
    case LOGDEV_ERROR_INTERNAL:
        trace.error(msgInternalError, event->m_fblockKey, event->m_functionId);
        break;
    case LOGDEV_NOTIFICATION:
    case LOGDEV_NOTIFICATION_REMOVED:
        break;
    default:
        trace.warning(msgUnexpectedReason, event->m_reason, event->m_fblockKey, event->m_functionId);
        break;
    }
}
