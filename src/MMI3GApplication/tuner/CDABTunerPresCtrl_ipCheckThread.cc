/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CSocketAddressC1EiiPKc=0x086fbc14 _ZN14CSocketAddressD1Ev=0x086fbc68 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceIPCheckThread __asm__("d_09d0095c");
extern const char msgInitSockets[] __asm__("s_09698744");
extern const char msgSocketCreated[] __asm__("s_09698764");
extern const char msgConnectFailed[] __asm__("s_09698788");
extern const char msgClosed[] __asm__("s_096987c8");
extern const char msgConnected[] __asm__("s_096987e8");
extern const char msgSocketFailed[] __asm__("s_09698814");
extern const char msgInitFailed[] __asm__("s_09698834");
extern const char msgSendEvent[] __asm__("s_09698864");
extern const char textTrue[] __asm__("s_0969880c");
extern const char textFalse[] __asm__("s_0969885c");
extern const char msgWaitForever[] __asm__("s_0969888c");

class CSocketAddress {
public:
    CSocketAddress(int family, int port, const char *host);
    ~CSocketAddress();

private:
    int m_0[3];
};

extern const char *ipCheckAddress __asm__("d_09a50284");
int hbInitSockets() __asm__("FUN_08c7ae14");
int hbCreateSocket() __asm__("FUN_08c7ae34");
int hbConnect(int socket, const CSocketAddress &address) __asm__("FUN_08c7b0dc");
int hbClose(int socket) __asm__("FUN_0804d12c");

enum {
    IP_CHECK_PORT = 80,
    IP_CHECK_INTERVAL = 5000,
    WAIT_FOREVER = -1,
    INVALID_SOCKET = -1
};

int CDABTunerIPCheckThread::execute()
{
    bool available = false;
    CHBTrace trace(&traceIPCheckThread);
    if (!m_initialized) {
        trace.info(msgInitSockets);
        m_initialized = hbInitSockets();
    }
    if (m_initialized == 1) {
        if (m_socket == INVALID_SOCKET) {
            m_socket = hbCreateSocket();
            trace.info(msgSocketCreated, m_socket);
        }
        if (m_socket != INVALID_SOCKET) {
            CSocketAddress address(2, IP_CHECK_PORT, ipCheckAddress);
            if (!hbConnect(m_socket, address)) {
                trace.info(msgConnectFailed, ipCheckAddress, IP_CHECK_PORT, IP_CHECK_INTERVAL);
                int result = hbClose(m_socket);
                trace.info(msgClosed, m_socket, result);
                m_socket = INVALID_SOCKET;
                return IP_CHECK_INTERVAL;
            }
            trace.info(msgConnected, ipCheckAddress, IP_CHECK_PORT);
            available = true;
            int result = hbClose(m_socket);
            trace.info(msgClosed, m_socket, result);
            m_socket = INVALID_SOCKET;
        } else {
            trace.error(msgSocketFailed);
        }
    } else {
        trace.error(msgInitFailed);
    }
    trace.info(msgSendEvent, available ? textTrue : textFalse);
    notifyAvailable(available);
    trace.info(msgWaitForever);
    return WAIT_FOREVER;
}
