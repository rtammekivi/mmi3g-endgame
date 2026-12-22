/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char eventText[] __asm__("d_09980cfc");
extern const char connectedText[] __asm__("d_09980d28");
extern const char disconnectedText[] __asm__("d_09980d68");
extern const char statusText[] __asm__("d_09980da4");
extern const char connectResultText[] __asm__("d_09980ddc");
extern const char disconnectResultText[] __asm__("d_09980e0c");
extern const char resultFunctionText[] __asm__("d_09980e3c");
extern const char connectTimeoutText[] __asm__("d_09980e70");
extern const char disconnectTimeoutText[] __asm__("d_09980e9c");
extern const char timeoutFunctionText[] __asm__("d_09980ecc");
extern const char connectErrorText[] __asm__("d_09980f00");
extern const char disconnectErrorText[] __asm__("d_09980f2c");
extern const char errorFunctionText[] __asm__("d_09980f60");
extern const char internalErrorText[] __asm__("d_09980f94");
extern const char reasonText[] __asm__("d_09980fd4");

static inline int isActive(int state)
{
    return state == 3 || state == 1;
}

void CGGenLogDevCtrl::processEvent(const CLogDevEvent &event)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(eventText, m_address);
    switch (event.m_reason) {
    case REASON_CONNECTED:
        if (m_state == 0)
            processConnected();
        else
            trace.info(connectedText);
        break;
    case REASON_DISCONNECTED:
        if (isActive(m_state) || m_state == 1)
            processDisconnected();
        else
            trace.info(disconnectedText);
        break;
    case REASON_STATUS:
        trace.error(statusText, event.m_function);
        break;
    case REASON_RESULT:
        if (event.m_function == FUNCTION_CONNECT) {
            if (m_connectPending == PENDING_ALLOCATE) {
                processConnectResult(event);
            } else {
                trace.warning(connectResultText);
            }
        } else if (event.m_function == FUNCTION_DISCONNECT) {
            if (m_connectPending == PENDING_DEALLOCATE) {
                processDisconnectResult(event);
            } else {
                trace.warning(disconnectResultText);
            }
        } else {
            trace.error(resultFunctionText, event.m_function);
        }
        break;
    case REASON_TIMEOUT:
        if (event.m_function == FUNCTION_CONNECT) {
            if (m_connectPending == PENDING_ALLOCATE) {
                processConnectTimeout();
            } else {
                trace.warning(connectTimeoutText);
                m_connect->clear();
            }
        } else if (event.m_function == FUNCTION_DISCONNECT) {
            if (m_connectPending == PENDING_DEALLOCATE) {
                processDisconnectTimeout();
            } else {
                trace.warning(disconnectTimeoutText);
                m_disconnect->clear();
            }
        } else {
            trace.error(timeoutFunctionText, event.m_function);
        }
        break;
    case REASON_ERROR:
        if (event.m_function == FUNCTION_CONNECT) {
            if (m_connectPending == PENDING_ALLOCATE) {
                processConnectError(event);
            } else {
                trace.warning(connectErrorText);
                m_connect->clear();
            }
        } else if (event.m_function == FUNCTION_DISCONNECT) {
            if (m_connectPending == PENDING_DEALLOCATE) {
                processDisconnectError(event);
            } else {
                trace.warning(disconnectErrorText);
                m_disconnect->clear();
            }
        } else {
            trace.error(errorFunctionText, event.m_function);
        }
        break;
    case REASON_INTERNAL_ERROR:
        trace.error(internalErrorText, event.m_function);
        break;
    case 6:
    case 13:
        break;
    default:
        trace.error(reasonText, event.m_reason, event.m_function);
        break;
    }
}
