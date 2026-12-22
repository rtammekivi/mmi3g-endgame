/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGAllocLogDevCtrl.h"

extern const char processExtDeallocateResultText[] __asm__("d_0997ff44");
extern const char processExtDeallocateResultMismatchText[] __asm__("d_0997ff78");
extern const char processExtDeallocateResultUnexpectedText[] __asm__("d_0997ffac");
extern const char processDeallocateResultText[] __asm__("d_099802e8");
extern const char processDeallocateResultMismatchText[] __asm__("d_0998031c");
extern const char processDeallocateResultUnexpectedText[] __asm__("d_0998034c");
extern const char processAllocateResultText[] __asm__("d_09980704");
extern const char processAllocateResultMismatchText[] __asm__("d_09980734");
extern const char processAllocateResultUnexpectedText[] __asm__("d_09980764");

void CGAllocLogDevCtrl::processExtDeallocateResult(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(processExtDeallocateResultText, m_address, m_source);
    if (m_client) {
        if (m_extDeallocate->m_source.value() != m_source)
            hbAssertFailed(510, allocateCtrlFile);
        CSourceAllocateClient *client = m_client;
        unsigned char source = m_source;
        m_client = 0;
        m_source = 0;
        m_instance = 0;
        m_net = 0;
        m_pending = PENDING_NONE;
        if (m_extDeallocate->m_source.value() == source) {
            unsigned short device = m_device->m_66;
            m_diagnostics->deallocateDone(device, m_address >> 8, (unsigned char)m_address, source);
            int net = m_extDeallocate->m_net.value();
            unsigned char instance = m_extDeallocate->m_instance.value();
            client->deallocateResult(m_address, net, instance, source, 1);
        } else {
            trace.error(processExtDeallocateResultMismatchText, source, m_extDeallocate->m_source.value());
            int net = m_extDeallocate->m_net.value();
            unsigned char instance = m_extDeallocate->m_instance.value();
            client->deallocateResult(m_address, net, instance, source, 0);
        }
    } else {
        trace.error(processExtDeallocateResultUnexpectedText);
    }
}

void CGAllocLogDevCtrl::processDeallocateResult(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(processDeallocateResultText, m_address, m_source);
    if (m_client) {
        if (m_deallocate->m_source.value() != m_source)
            hbAssertFailed(463, allocateCtrlFile);
        CSourceAllocateClient *client = m_client;
        unsigned char source = m_source;
        unsigned char net = m_net;
        m_client = 0;
        m_source = 0;
        m_net = 0;
        m_pending = PENDING_NONE;
        int type = deallocateNetType(net);
        if (m_deallocate->m_source.value() == source) {
            unsigned short device = m_device->m_66;
            m_diagnostics->deallocateDone(device, m_address >> 8, (unsigned char)m_address, source);
            unsigned char instance = this->device() >> 12;
            client->deallocateResult(m_address, type, instance, source, 1);
        } else {
            trace.error(processDeallocateResultMismatchText, source, m_deallocate->m_source.value());
            unsigned char instance = this->device() >> 12;
            client->deallocateResult(m_address, type, instance, source, 0);
        }
    } else {
        trace.error(processDeallocateResultUnexpectedText);
    }
}

void CGAllocLogDevCtrl::processAllocateResult(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(processAllocateResultText, m_address, m_source);
    if (m_client) {
        if (m_allocate->m_source.value() != m_source)
            hbAssertFailed(354, allocateCtrlFile);
        CSourceAllocateClient *client = m_client;
        unsigned char source = m_source;
        unsigned char net = m_net;
        m_client = 0;
        m_source = 0;
        m_net = 0;
        m_pending = PENDING_NONE;
        int type = allocateNetType(net);
        if (m_allocate->m_source.value() == source) {
            CChannelList channels;
            CMostPayload data = m_allocate->m_channels.value();
            for (unsigned i = 0; i < data.size(); i++)
                channels.append(data.data()[i]);
            unsigned short device = m_device->m_66;
            m_diagnostics->allocateDone(device, m_address >> 8, (unsigned char)m_address, source, data);
            unsigned char instance = this->device() >> 12;
            unsigned char delay = m_allocate->m_delay.value();
            client->allocateResult(m_address, type, instance, source, channels, delay, 1);
        } else {
            trace.error(processAllocateResultMismatchText, source, m_allocate->m_source.value());
            unsigned char instance = this->device() >> 12;
            client->allocateResult(m_address, type, instance, source, CChannelList(), 0, 0);
        }
    } else {
        trace.error(processAllocateResultUnexpectedText);
    }
}
