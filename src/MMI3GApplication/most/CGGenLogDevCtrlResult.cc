/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char connectResultText[] __asm__("d_099809e4");
extern const char connectMismatchText[] __asm__("d_09980a10");
extern const char connectUnexpectedText[] __asm__("d_09980a40");
extern const char disconnectResultText[] __asm__("d_09980a64");
extern const char disconnectMismatchText[] __asm__("d_09980a94");
extern const char disconnectUnexpectedText[] __asm__("d_09980ac8");

void CGGenLogDevCtrl::processConnectResult(const CLogDevEvent &)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(connectResultText, m_address, m_sink);
    if (m_connectClient && m_connectPending) {
        CSinkConnectClient *client = m_connectClient;
        unsigned char sink = m_sink;
        m_connectClient = 0;
        m_sink = 0;
        m_connectPending = PENDING_NONE;
        if (m_connect->m_524.value() == sink) {
            unsigned short device = m_device->m_66;
            m_diagnostics->connectDone(device, m_address >> 8, (unsigned char)m_address, sink);
            client->connectResult(m_address, sink, 1);
        } else {
            trace.error(connectMismatchText, sink, m_connect->m_524.value());
            client->connectResult(m_address, sink, 0);
        }
    } else {
        trace.error(connectUnexpectedText);
    }
}

void CGGenLogDevCtrl::processDisconnectResult(const CLogDevEvent &)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(disconnectResultText, m_address, m_sink);
    if (m_connectClient && m_connectPending) {
        if (m_disconnect->m_432.value() != m_sink)
            hbAssertFailed(628, generalCtrlFile);
        CSinkConnectClient *client = m_connectClient;
        unsigned char sink = m_sink;
        m_connectClient = 0;
        m_sink = 0;
        m_connectPending = PENDING_NONE;
        if (m_disconnect->m_432.value() == sink) {
            unsigned short device = m_device->m_66;
            m_diagnostics->disconnectDone(device, m_address >> 8, (unsigned char)m_address, sink);
            client->disconnectResult(m_address, sink, 1);
        } else {
            trace.error(disconnectMismatchText, sink, m_disconnect->m_432.value());
            client->disconnectResult(m_address, sink, 0);
        }
    } else {
        trace.error(disconnectUnexpectedText);
    }
}
