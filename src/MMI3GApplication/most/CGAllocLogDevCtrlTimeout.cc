/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGAllocLogDevCtrl.h"

extern const char processExtDeallocateTimeoutText[] __asm__("d_09980378");
extern const char processExtDeallocateTimeoutUnexpectedText[] __asm__("d_099803ac");
extern const char processDeallocateTimeoutText[] __asm__("d_099803d8");
extern const char processDeallocateTimeoutUnexpectedText[] __asm__("d_0998040c");
extern const char processExtAllocateTimeoutText[] __asm__("d_099805b4");
extern const char processExtAllocateTimeoutUnexpectedText[] __asm__("d_099805e8");
extern const char processAllocateTimeoutText[] __asm__("d_09980614");
extern const char processAllocateTimeoutUnexpectedText[] __asm__("d_09980644");

void CGAllocLogDevCtrl::processExtDeallocateTimeout(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.warning(processExtDeallocateTimeoutText, m_address, m_source);
    m_extDeallocate->clear();
    if (m_client) {
        if (m_retries <= deallocateTimeoutRetries()) {
            raiseExtDeallocate(m_client, m_source, m_net, m_instance);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->deallocateTimeout(device, m_address >> 8, (unsigned char)m_address, m_source);
            CSourceAllocateClient *client = m_client;
            unsigned char source = m_source;
            unsigned char net = m_net;
            unsigned char instance = m_instance;
            m_client = 0;
            m_source = 0;
            m_net = 0;
            m_instance = 0;
            m_pending = PENDING_NONE;
            client->deallocateResult(m_address, net, instance, source, 0);
        }
    } else {
        trace.error(processExtDeallocateTimeoutUnexpectedText);
    }
}

void CGAllocLogDevCtrl::processDeallocateTimeout(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.warning(processDeallocateTimeoutText, m_address, m_source);
    m_deallocate->clear();
    if (m_client) {
        if (m_retries <= deallocateTimeoutRetries()) {
            raiseDeallocate(m_client, m_source, 2);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->deallocateTimeout(device, m_address >> 8, (unsigned char)m_address, m_source);
            CSourceAllocateClient *client = m_client;
            unsigned char source = m_source;
            unsigned char net = m_net;
            m_client = 0;
            m_source = 0;
            m_net = 0;
            m_pending = PENDING_NONE;
            int type = deallocateNetType(net);
            unsigned char instance = this->device() >> 12;
            client->deallocateResult(m_address, type, instance, source, 0);
        }
    } else {
        trace.error(processDeallocateTimeoutUnexpectedText);
    }
}

void CGAllocLogDevCtrl::processExtAllocateTimeout(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.warning(processExtAllocateTimeoutText, m_address, m_source);
    m_extAllocate->clear();
    if (m_client) {
        if (m_retries <= allocateTimeoutRetries()) {
            raiseExtAllocate(m_client, m_source, m_net, m_instance);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->allocateTimeout(device, m_address >> 8, (unsigned char)m_address, m_source);
            CSourceAllocateClient *client = m_client;
            unsigned char source = m_source;
            unsigned char net = m_net;
            unsigned char instance = m_instance;
            m_client = 0;
            m_source = 0;
            m_net = 0;
            m_instance = 0;
            m_pending = PENDING_NONE;
            unsigned char delay = m_allocate->m_delay.value();
            client->allocateResult(m_address, net, instance, source, CChannelList(), delay, 0);
        }
    } else {
        trace.error(processExtAllocateTimeoutUnexpectedText);
    }
}

void CGAllocLogDevCtrl::processAllocateTimeout(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.warning(processAllocateTimeoutText, m_address, m_source);
    m_allocate->clear();
    if (m_client) {
        if (m_retries <= allocateTimeoutRetries()) {
            raiseAllocate(m_client, m_source, 2);
        } else {
            unsigned short device = m_device->m_66;
            m_diagnostics->allocateTimeout(device, m_address >> 8, (unsigned char)m_address, m_source);
            CSourceAllocateClient *client = m_client;
            unsigned char source = m_source;
            unsigned char net = m_net;
            m_client = 0;
            m_source = 0;
            m_pending = PENDING_NONE;
            m_net = 0;
            int type = allocateNetType(net);
            unsigned char instance = this->device() >> 12;
            unsigned char delay = m_allocate->m_delay.value();
            client->allocateResult(m_address, type, instance, source, CChannelList(), delay, 0);
        }
    } else {
        trace.error(processAllocateTimeoutUnexpectedText);
    }
}
