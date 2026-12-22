/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGNavDevAMClient.h"

extern const char s_enteringConnectedSetNotificationsOnAudioManager[] __asm__("s_09844f90");
extern const char s_registerSourceOnAudioManagerFBlock0xInstanceID[] __asm__("s_09844fc8");
extern const char s_enteringDisconnectedClearNotificationsOnAudioManager[] __asm__("s_09845008");
extern const char s_navAudioClientDisconnectedFBlock0xInstanceId[] __asm__("s_09845044");
extern const char s_receivedAudioManagementAvailableRegisteringNavigationAudioSo[] __asm__("s_098450b0");
extern const char s_receivedResponseStartAudioSourceAudioSourceSink[] __asm__("s_098450f8");
extern const char s_receivedResponseSetAudibleAudioSourceSourceSinkStartAFA[] __asm__("s_09845138");
extern const char s_receivedResponseStopAudioSourceSourceSinkAbortAFA[] __asm__("s_09845184");
extern const char s_unprocessedAudioManagementEvent[] __asm__("s_098451c8");
extern const char s_fBlock0xInstanceId[] __asm__("s_09845208");

extern const CHBTraceInfo traceNavAudioManagementClient __asm__("d_09d0f6ec");


void CGNavDevAMClient::connect(int block, unsigned char instance)
{
    CHBTrace trace(&traceNavAudioManagementClient);
    m_block = block;
    m_instance = instance;
    if (trace.isEnabled(64))
        trace.debug(s_enteringConnectedSetNotificationsOnAudioManager);
    m_proxy->request(0xc0000005, this);
    m_proxy->request(0x80000000, this);
    m_proxy->request(0x80000003, this);
    m_proxy->request(0x80000001, this);
    m_proxy->request(0x80000004, this);
    if (trace.isEnabled(64))
        trace.debug(s_registerSourceOnAudioManagerFBlock0xInstanceID, m_block, m_instance);
    m_proxy->registerSource(m_announcementSource, m_block, m_instance, 1);
    m_proxy->registerSource(m_mixSource, m_block, m_instance, 1);
}

void CGNavDevAMClient::disconnect()
{
    CHBTrace trace(&traceNavAudioManagementClient);
    m_block = 0;
    m_instance = 0;
    if (trace.isEnabled(64))
        trace.debug(s_enteringDisconnectedClearNotificationsOnAudioManager);
    m_proxy->remove(0xc0000005, this);
    m_proxy->remove(0x80000000, this);
    m_proxy->remove(0x80000003, this);
    m_proxy->remove(0x80000001, this);
    m_proxy->remove(0x80000004, this);
    if (trace.isEnabled(64))
        trace.debug(s_navAudioClientDisconnectedFBlock0xInstanceId, m_block, m_instance);
}

void CGNavDevAMClient::onMessage(const CAudioManagementEvent &event)
{
    CHBTrace trace(&traceNavAudioManagementClient);
    switch (event.id()) {
    case 0xc0000005: {
        int state = m_proxy->state();
        const int registered = m_proxy->registered();
        if (state == 2) {
            if (registered) {
                if (trace.isEnabled(64))
                    trace.debug(s_receivedAudioManagementAvailableRegisteringNavigationAudioSo);
                m_proxy->registerSource(m_announcementSource, m_block, m_instance, 1);
                m_proxy->registerSource(m_mixSource, m_block, m_instance, 1);
            }
        }
        break;
    }
    case 0x80000000: {
        int source = m_proxy->source();
        int sink = m_proxy->sink();
        if (m_announcementSource == source || m_mixSource == source) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedResponseStartAudioSourceAudioSourceSink, navAudioSourceName(source), source, sink);
            m_proxy->fadeToConnection(source, sink);
        }
        break;
    }
    case 0x80000001: {
        int source = m_proxy->source();
        int sink = m_proxy->sink();
        if (m_announcementSource == source || m_mixSource == source) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedResponseSetAudibleAudioSourceSourceSinkStartAFA, navAudioSourceName(source), source, sink);
            m_announcements->start(1);
        }
        break;
    }
    case 0x80000003:
    case 0x80000004: {
        int source = m_proxy->source();
        int sink = m_proxy->sink();
        if (m_announcementSource == source || m_mixSource == source) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedResponseStopAudioSourceSourceSinkAbortAFA, navAudioSourceName(source), source, sink);
            m_announcements->abort();
        }
        break;
    }
    default:
        trace.warning(s_unprocessedAudioManagementEvent, event.id());
        break;
    }
}

CHBString CGNavDevAMClient::toString() const
{
    CHBString text;
    text.format(s_fBlock0xInstanceId, m_block, m_instance);
    return text;
}
