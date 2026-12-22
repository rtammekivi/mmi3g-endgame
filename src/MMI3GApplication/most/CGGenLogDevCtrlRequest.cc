/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char raiseConnectText[] __asm__("d_0998086c");
extern const char raiseDisconnectText[] __asm__("d_0998089c");
extern const char connectPendingText[] __asm__("d_099808d0");
extern const char noChannelsText[] __asm__("d_09980904");
extern const char disconnectPendingText[] __asm__("d_09980938");

int CGGenLogDevCtrl::raiseConnect(CSinkConnectClient *client, int sink, int delay, const CMostPayload &channels)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(raiseConnectText, m_address, sink);
    unsigned short device = m_device->m_66;
    m_diagnostics->connectStarted(device, m_address >> 8, (unsigned char)m_address, sink, channels);
    m_connectClient = client;
    m_sink = sink;
    m_connectPending = PENDING_ALLOCATE;
    if (!m_connect->setSink(sink))
        hbAssertFailed(155, generalCtrlFile);
    if (!m_connect->setDelay(delay))
        hbAssertFailed(156, generalCtrlFile);
    if (!m_connect->setChannels(channels))
        hbAssertFailed(157, generalCtrlFile);
    if (!m_connect->send())
        hbAssertFailed(158, generalCtrlFile);
    m_connect->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGGenLogDevCtrl::raiseDisconnect(CSinkConnectClient *client, int sink)
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(raiseDisconnectText, m_address, sink);
    unsigned short device = m_device->m_66;
    m_diagnostics->disconnectStarted(device, m_address >> 8, (unsigned char)m_address, sink);
    m_connectClient = client;
    m_sink = sink;
    m_connectPending = PENDING_DEALLOCATE;
    if (!m_disconnect->setSink(sink))
        hbAssertFailed(181, generalCtrlFile);
    if (!m_disconnect->send())
        hbAssertFailed(182, generalCtrlFile);
    m_disconnect->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGGenLogDevCtrl::connect(CSinkConnectClient *client, int sink, int delay, const char *channels, int count)
{
    CHBTrace trace(&generalCtrlInfo);
    int result = 0;
    if (m_connectClient || m_connectPending) {
        trace.error(connectPendingText, m_address, sink);
    } else if (!channels) {
        trace.error(noChannelsText, m_address, sink);
    } else {
        m_connection.m_delay = delay;
        m_connection.m_channels = CMostPayload();
        for (int i = 0; i < count; i++)
            m_connection.m_channels.add(channels[i]);
        m_retries = 0;
        result = raiseConnect(client, sink, m_connection.m_delay, m_connection.m_channels);
    }
    return result;
}

int CGGenLogDevCtrl::disconnect(CSinkConnectClient *client, int sink)
{
    CHBTrace trace(&generalCtrlInfo);
    int result = 0;
    if (m_connectClient || m_connectPending) {
        trace.error(disconnectPendingText, m_address, sink);
    } else {
        m_retries = 0;
        result = raiseDisconnect(client, sink);
    }
    return result;
}
