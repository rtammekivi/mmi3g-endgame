/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGGenLogDevCtrl.h"

extern const char readyText[] __asm__("d_09981098");
extern const char wrongStateText[] __asm__("d_099810d8");
extern const char disconnectedText[] __asm__("d_09981134");
extern const char connectPendingText[] __asm__("d_09981178");
extern const char disconnectPendingText[] __asm__("d_099811a4");
extern const char allocatePendingText[] __asm__("d_099811d4");
extern const char deallocatePendingText[] __asm__("d_09981204");

void CGGenLogDevCtrl::raiseReady()
{
    CHBTrace trace(&generalCtrlInfo);
    int i = 0;
    trace.info(readyText, m_address);
    if (m_state == 2) {
        m_state = 3;
        for (; i < m_clients.count(); i++)
            m_clients.at(i)->ready(m_address);
    } else {
        hbAssertFailed(364, generalCtrlFile);
        trace.info(wrongStateText);
    }
}

unsigned CGGenLogDevCtrl::quantity(unsigned char source)
{
    unsigned quantity = 0;
    int index = m_72.find(source);
    if (index != -1)
        quantity = *m_72.at(index).m_data;
    return quantity;
}

void CGGenLogDevCtrl::processDisconnected()
{
    CHBTrace trace(&generalCtrlInfo);
    trace.info(disconnectedText, m_address, m_source, m_sink);
    m_state = 0;
    if (m_connectClient && m_connectPending == PENDING_ALLOCATE) {
        trace.info(connectPendingText);
        CSinkConnectClient *client = m_connectClient;
        unsigned char sink = m_sink;
        m_connectClient = 0;
        m_connectPending = PENDING_NONE;
        m_sink = 0;
        client->connectResult(m_address, sink, 0);
    }
    if (m_connectClient && m_connectPending == PENDING_DEALLOCATE) {
        trace.info(disconnectPendingText);
        CSinkConnectClient *client = m_connectClient;
        unsigned char sink = m_sink;
        m_connectClient = 0;
        m_connectPending = PENDING_NONE;
        m_sink = 0;
        client->disconnectResult(m_address, sink, 1);
    }
    if (m_client && m_pending == PENDING_ALLOCATE) {
        trace.info(allocatePendingText);
        CSourceAllocateClient *client = m_client;
        unsigned char source = m_source;
        unsigned char net = m_net;
        unsigned char instance = m_instance;
        m_client = 0;
        m_source = 0;
        m_pending = PENDING_NONE;
        m_net = 0;
        m_instance = 0;
        client->allocateResult(m_address, net, instance, source, CChannelList(), 0, 0);
    }
    if (m_client && m_pending == PENDING_DEALLOCATE) {
        trace.info(deallocatePendingText);
        CSourceAllocateClient *client = m_client;
        unsigned char source = m_source;
        unsigned char net = m_net;
        unsigned char instance = m_instance;
        m_client = 0;
        m_pending = PENDING_NONE;
        m_source = 0;
        m_net = 0;
        m_instance = 0;
        client->deallocateResult(m_address, net, instance, source, 1);
    }
    clearData();
    m_client = 0;
    m_pending = PENDING_NONE;
    m_source = 0;
    m_sink = 0;
    m_connectClient = 0;
    m_connectPending = PENDING_NONE;
    m_connection.m_channels = CMostPayload();
    for (int i = 0; i < m_clients.count(); i++)
        m_clients.at(i)->disconnected(m_address);
}
