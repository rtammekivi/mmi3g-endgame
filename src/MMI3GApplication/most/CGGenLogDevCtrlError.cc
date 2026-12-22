/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char connectErrorText[] __asm__("d_09980b98");
extern const char connectCodeText[] __asm__("d_09980bc4");
extern const char connectUnexpectedText[] __asm__("d_09980bf0");
extern const char connectCorruptText[] __asm__("d_09980c14");
extern const char disconnectErrorText[] __asm__("d_09980c44");
extern const char disconnectCodeText[] __asm__("d_09980c74");
extern const char disconnectUnexpectedText[] __asm__("d_09980ca4");
extern const char disconnectCorruptText[] __asm__("d_09980ccc");

void CGGenLogDevCtrl::processConnectError(const CLogDevEvent &)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.error(connectErrorText, m_address, m_sink);
    if (m_connect->isErrorPending()) {
        unsigned char code = m_connect->errorCode();
        CMostPayload data = m_connect->errorData();
        trace.error(connectCodeText, code);
        m_connect->clear();
        if (m_retries <= connectErrorRetries(code, data) || m_retries <= maxRetries(code, data)) {
            raiseConnect(m_connectClient, m_sink, m_connection.m_delay, m_connection.m_channels);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->connectFailed(code, data, device, m_address >> 8, (unsigned char)m_address, m_sink);
            if (m_connectClient && m_connectPending) {
                CSinkConnectClient *client = m_connectClient;
                unsigned char sink = m_sink;
                m_connectClient = 0;
                m_sink = 0;
                m_connectPending = PENDING_NONE;
                client->connectResult(m_address, sink, 0);
            } else {
                trace.error(connectUnexpectedText);
            }
        }
    } else {
        hbAssertFailed(734, generalCtrlFile);
        trace.error(connectCorruptText);
    }
}

void CGGenLogDevCtrl::processDisconnectError(const CLogDevEvent &)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.error(disconnectErrorText, m_address, m_sink);
    if (m_disconnect->isErrorPending()) {
        unsigned char code = m_disconnect->errorCode();
        CMostPayload data = m_disconnect->errorData();
        trace.error(disconnectCodeText, code);
        m_disconnect->clear();
        if (m_retries <= disconnectErrorRetries(code, data) || m_retries <= maxRetries(code, data)) {
            raiseDisconnect(m_connectClient, m_sink);
        } else if (m_connectClient && m_connectPending) {
            unsigned short device = m_device->m_66;
            m_diagnostics->disconnectFailed(code, data, device, m_address >> 8, (unsigned char)m_address, m_sink);
            CSinkConnectClient *client = m_connectClient;
            unsigned char sink = m_sink;
            m_connectClient = 0;
            m_sink = 0;
            m_connectPending = PENDING_NONE;
            client->disconnectResult(m_address, sink, 0);
        } else {
            trace.error(disconnectUnexpectedText);
        }
    } else {
        hbAssertFailed(781, generalCtrlFile);
        trace.error(disconnectCorruptText);
    }
}
