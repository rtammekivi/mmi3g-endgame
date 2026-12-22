/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGAllocLogDevCtrl.h"

extern const char raiseAllocateText[] __asm__("d_0997ffd8");
extern const char allocatePendingText[] __asm__("d_0998000c");
extern const char raiseExtAllocateText[] __asm__("d_09980044");
extern const char extAllocatePendingText[] __asm__("d_09980078");
extern const char raiseDeallocateText[] __asm__("d_099800b0");
extern const char deallocatePendingText[] __asm__("d_099800e4");
extern const char extDeallocatePendingText[] __asm__("d_099801e8");

int CGAllocLogDevCtrl::raiseAllocate(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(raiseAllocateText, m_address, source);
    unsigned short device = m_device->m_66;
    m_diagnostics->allocateStarted(device, m_address >> 8, (unsigned char)m_address, source);
    m_client = client;
    m_source = source;
    m_instance = this->device() >> 12;
    m_net = net;
    m_pending = PENDING_ALLOCATE;
    if (!m_allocate->setSource(source))
        hbAssertFailed(249, allocateCtrlFile);
    if (!m_allocate->send())
        hbAssertFailed(250, allocateCtrlFile);
    m_allocate->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGAllocLogDevCtrl::allocate(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&allocateCtrlInfo);
    int result = 0;
    if (m_client) {
        trace.error(allocatePendingText, m_address, source);
    } else {
        m_retries = 0;
        result = raiseAllocate(client, source, net);
    }
    return result;
}

int CGAllocLogDevCtrl::raiseExtAllocate(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(raiseExtAllocateText, m_address, source);
    unsigned short device = m_device->m_66;
    m_diagnostics->allocateStarted(device, m_address >> 8, (unsigned char)m_address, source);
    m_client = client;
    m_source = source;
    m_instance = instance;
    m_net = net;
    m_pending = PENDING_ALLOCATE;
    if (!m_extAllocate->setSource(source))
        hbAssertFailed(276, allocateCtrlFile);
    if (!m_extAllocate->setNet(net))
        hbAssertFailed(277, allocateCtrlFile);
    if (!m_extAllocate->setInstance(instance))
        hbAssertFailed(278, allocateCtrlFile);
    if (!m_extAllocate->send())
        hbAssertFailed(279, allocateCtrlFile);
    m_extAllocate->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGAllocLogDevCtrl::allocateExternal(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance)
{
    CHBTrace trace(&allocateCtrlInfo);
    int result = 0;
    if (m_client) {
        trace.error(extAllocatePendingText, m_address, source);
    } else {
        m_retries = 0;
        result = raiseExtAllocate(client, source, net, instance);
    }
    return result;
}

int CGAllocLogDevCtrl::raiseDeallocate(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(raiseDeallocateText, m_address, source);
    unsigned short device = m_device->m_66;
    m_diagnostics->deallocateStarted(device, m_address >> 8, (unsigned char)m_address, source);
    m_client = client;
    m_source = source;
    m_instance = this->device() >> 12;
    m_net = net;
    m_pending = PENDING_DEALLOCATE;
    if (!m_deallocate->setSource(source))
        hbAssertFailed(306, allocateCtrlFile);
    if (!m_deallocate->send())
        hbAssertFailed(307, allocateCtrlFile);
    m_deallocate->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGAllocLogDevCtrl::deallocate(CSourceAllocateClient *client, unsigned source, int net)
{
    CHBTrace trace(&allocateCtrlInfo);
    int result = 0;
    if (m_client) {
        trace.error(deallocatePendingText, m_address, source);
    } else {
        m_retries = 0;
        result = raiseDeallocate(client, source, net);
    }
    return result;
}

int CGAllocLogDevCtrl::raiseExtDeallocate(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.info(raiseDeallocateText, m_address, source);
    unsigned short device = m_device->m_66;
    m_diagnostics->deallocateStarted(device, m_address >> 8, (unsigned char)m_address, source);
    m_client = client;
    m_source = source;
    m_instance = instance;
    m_net = net;
    m_pending = PENDING_DEALLOCATE;
    if (!m_extDeallocate->setSource(source))
        hbAssertFailed(334, allocateCtrlFile);
    if (!m_extDeallocate->setNet(net))
        hbAssertFailed(335, allocateCtrlFile);
    if (!m_extDeallocate->setInstance(instance))
        hbAssertFailed(336, allocateCtrlFile);
    if (!m_extDeallocate->send())
        hbAssertFailed(337, allocateCtrlFile);
    m_extDeallocate->startNotificationCheck();
    m_retries++;
    return 1;
}

int CGAllocLogDevCtrl::deallocateExternal(CSourceAllocateClient *client, unsigned source, int net, unsigned char instance)
{
    CHBTrace trace(&allocateCtrlInfo);
    int result = 0;
    if (m_client) {
        trace.error(extDeallocatePendingText, m_address, source);
    } else {
        m_retries = 0;
        result = raiseExtDeallocate(client, source, net, instance);
    }
    return result;
}
