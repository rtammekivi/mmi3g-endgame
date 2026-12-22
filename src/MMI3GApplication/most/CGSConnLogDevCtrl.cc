/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSConnLogDevCtrl.h"

extern const char raiseSourceConnectText[] __asm__("d_0997fa1c");
extern const char connectPendingText[] __asm__("d_0997fa50");
extern const char raiseSourceDisconnectText[] __asm__("d_0997fa88");
extern const char disconnectPendingText[] __asm__("d_0997fabc");

int CGSConnLogDevCtrl::raiseSourceConnect(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&sourceConnectInfo);
    trace.info(raiseSourceConnectText, m_address, source);
    unsigned short device = m_device->m_66;
    m_diagnostics->sourceConnectStarted(device, m_address >> 8, (unsigned char)m_address, source, m_channels);
    m_client = client;
    m_source = source;
    m_instance = this->device() >> 12;
    m_net = net;
    m_pending = PENDING_ALLOCATE;
    if (!m_sourceConnect->setSource(source))
        hbAssertFailed(181, sourceConnectFile);
    if (!m_sourceConnect->setChannels(m_channels))
        hbAssertFailed(182, sourceConnectFile);
    if (!m_sourceConnect->send())
        hbAssertFailed(183, sourceConnectFile);
    m_sourceConnect->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGSConnLogDevCtrl::connectSource(CSourceAllocateClient *client, unsigned source, const CMostPayload &channels, int net)
{
    CHBTrace trace(&sourceConnectInfo);
    int result = 0;
    if (m_client) {
        trace.error(connectPendingText, m_address, source);
    } else {
        m_retries = 0;
        m_channels = channels;
        result = raiseSourceConnect(client, source, net);
    }
    return result;
}

int CGSConnLogDevCtrl::raiseSourceDisconnect(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&sourceConnectInfo);
    trace.info(raiseSourceDisconnectText, m_address, source);
    unsigned short device = m_device->m_66;
    m_diagnostics->sourceDisconnectStarted(device, m_address >> 8, (unsigned char)m_address, source);
    m_client = client;
    m_source = source;
    m_instance = this->device() >> 12;
    m_net = net;
    m_pending = PENDING_DEALLOCATE;
    if (!m_sourceDisconnect->setSource(source))
        hbAssertFailed(210, sourceConnectFile);
    if (!m_sourceDisconnect->send())
        hbAssertFailed(211, sourceConnectFile);
    m_sourceDisconnect->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGSConnLogDevCtrl::disconnectSource(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&sourceConnectInfo);
    int result = 0;
    if (m_client) {
        trace.error(disconnectPendingText, m_address, source);
    } else {
        m_retries = 0;
        result = raiseSourceDisconnect(client, source, net);
    }
    return result;
}
