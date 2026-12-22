/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char connectTimeoutText[] __asm__("d_09980af0");
extern const char connectUnexpectedText[] __asm__("d_09980b1c");
extern const char disconnectTimeoutText[] __asm__("d_09980b40");
extern const char disconnectUnexpectedText[] __asm__("d_09980b70");

void CGGenLogDevCtrl::processConnectTimeout()
{
    CHBTrace trace(&generalCtrlInfo);
    trace.warning(connectTimeoutText, m_address, m_sink);
    m_connect->clear();
    if (m_connectClient && m_connectPending) {
        if (m_retries <= connectTimeoutRetries()) {
            raiseConnect(m_connectClient, m_sink, m_connection.m_delay, m_connection.m_channels);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->connectTimeout(device, m_address >> 8, (unsigned char)m_address, m_sink);
            CSinkConnectClient *client = m_connectClient;
            unsigned char sink = m_sink;
            m_connectClient = 0;
            m_sink = 0;
            m_connectPending = PENDING_NONE;
            client->connectResult(m_address, sink, 0);
        }
    } else {
        trace.error(connectUnexpectedText);
    }
}

void CGGenLogDevCtrl::processDisconnectTimeout()
{
    CHBTrace trace(&generalCtrlInfo);
    trace.warning(disconnectTimeoutText, m_address, m_sink);
    m_disconnect->clear();
    if (m_connectClient && m_connectPending) {
        if (m_retries <= disconnectTimeoutRetries()) {
            raiseDisconnect(m_connectClient, m_sink);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->disconnectTimeout(device, m_address >> 8, (unsigned char)m_address, m_sink);
            CSinkConnectClient *client = m_connectClient;
            unsigned char sink = m_sink;
            m_connectClient = 0;
            m_sink = 0;
            m_connectPending = PENDING_NONE;
            client->disconnectResult(m_address, sink, 0);
        }
    } else {
        trace.error(disconnectUnexpectedText);
    }
}
