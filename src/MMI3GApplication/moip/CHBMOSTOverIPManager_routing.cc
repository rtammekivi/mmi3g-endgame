/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBVersionC1Ett=0x08084d62 _ZN10CHBVersionD1Ev=0x08084da2 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN12CMoipPayloadC1Ev=0x0807dd08 _ZN12CMoipPayloadC1ERKS_=0x0807d454 _ZN12CMoipPayloadD1Ev=0x0807d524 _ZN12CMoipMessageC1Ev=0x0808cd14 _ZN12CMoipMessageC1ERKS_=0x0808cd84 _ZN12CMoipMessageD1Ev=0x0808cdc0 __movstrSI12_i4=0x0804d180 _ZN12CMostAddressC1Eitii=0x08063ac0 _ZN12CMostAddressD1Ev=0x08063ade _ZN16CMostAddressListC1Ei=0x080631a4 _ZN16CMostAddressListD1Ev=0x08063174 _ZN15CMostAddressSetC1Ev=0x080631c8 _ZN15CMostAddressSetD1Ev=0x0806318c _ZN20CMoipResourceRequestC1ERKS_=0x08182eb4 _ZN16CMoipProxyDeviceC1EhhPvS0_=0x08df305c */
#include "CHBMOSTOverIPManager.h"

extern const char s_unsupportedDeallocate[] __asm__("s_09403074");
extern const char s_navigation[] __asm__("s_094030cc");
extern const char s_unsupportedAllocate[] __asm__("s_094030d4");
extern const char s_allocateSuccess[] __asm__("s_09403128");
extern const char s_allocateFailed[] __asm__("s_0940316c");
extern const char s_deallocateSuccess[] __asm__("s_094031b0");
extern const char s_deallocateFailed[] __asm__("s_094031f8");
extern const char s_unexpectedInit[] __asm__("s_09402e30");
extern const char s_allocComplete[] __asm__("s_09402e78");
extern const char s_allocNoChannel[] __asm__("s_09402eac");
extern const char s_allocFailed[] __asm__("s_09402ee0");
extern const char s_unexpectedDeinit[] __asm__("s_09402f18");
extern const char s_deallocComplete[] __asm__("s_09402f64");
extern const char s_deallocNoChannel[] __asm__("s_09402f9c");
extern const char s_deallocFailed[] __asm__("s_09402fd4");

enum { FBLOCK_NAVIGATION = 0x52 };
enum { INIT_RESOURCE = 0x80000000, DEINIT_RESOURCE = 0x80000001 };
enum { ROUTING_OK = 0, ROUTING_NO_CHANNEL = 2 };
enum { ALLOCATE = 1, ALLOCATE_SUCCESS, ALLOCATE_FAILED, DEALLOCATE, DEALLOCATE_SUCCESS, DEALLOCATE_FAILED };

void CHBMOSTOverIPManager::deallocate(const CMoipRoutingEvent &event)
{
    m_pendingRequests.add((const CMoipResourceRequest &)event.m_type);
    if (event.m_fblock != FBLOCK_NAVIGATION)
        m_log.warning(2, s_unsupportedDeallocate, m_port, event.m_fblock);
    m_subSystem->disconnect(static_cast<CMoipSubSystemListener *>(this), s_navigation);
}

void CHBMOSTOverIPManager::allocate(const CMoipRoutingEvent &event)
{
    m_pendingRequests.add((const CMoipResourceRequest &)event.m_type);
    if (event.m_fblock != FBLOCK_NAVIGATION)
        m_log.warning(2, s_unsupportedAllocate, m_port, event.m_fblock);
    m_subSystem->connect(static_cast<CMoipSubSystemListener *>(this), s_navigation, CMoipPayload(), CMoipPayload());
}

void CHBMOSTOverIPManager::onSubSystemEvent(const CMostBrokerEvent &event)
{
    if (event.isResponse() || event.isError()) {
        if (event.hasId(INIT_RESOURCE)) {
            if (m_pendingRequests.count() == 0)
                m_log.warning(2, s_unexpectedInit);
            else {
                if (m_pendingRequests.at(0).m_type != MOIP_EVENT_ROUTING)
                    hbAssertFailed(734, moipManagerFile);
                unsigned char fblock = m_pendingRequests.at(0).m_event.m_resource.m_fblock;
                unsigned char instance = m_pendingRequests.at(0).m_event.m_resource.m_instance;
                const int &status = m_subSystem->m_status;
                if (status == ROUTING_OK) {
                    m_log.info(3, s_allocComplete, fblock, instance, m_subSystem->m_channels.size());
                    m_transport.sendAllocated(fblock, instance, m_subSystem->m_channels);
                } else if (status == ROUTING_NO_CHANNEL) {
                    m_log.info(3, s_allocNoChannel, fblock, instance);
                    m_transport.sendAllocateFailed(fblock, instance, 2);
                } else {
                    m_log.info(3, s_allocFailed, fblock, instance);
                    m_transport.sendAllocateFailed(fblock, instance, 1);
                }
                m_pendingRequests.remove(0, 0);
            }
        } else if (event.hasId(DEINIT_RESOURCE)) {
            if (m_pendingRequests.count() == 0)
                m_log.warning(2, s_unexpectedDeinit);
            else {
                if (m_pendingRequests.at(0).m_type != MOIP_EVENT_ROUTING)
                    hbAssertFailed(768, moipManagerFile);
                unsigned char fblock = m_pendingRequests.at(0).m_event.m_resource.m_fblock;
                unsigned char instance = m_pendingRequests.at(0).m_event.m_resource.m_instance;
                const int &status = m_subSystem->m_status;
                if (status == ROUTING_OK) {
                    const CMoipPayload &channels = m_pendingRequests.at(0).m_data;
                    m_log.info(3, s_deallocComplete, fblock, instance, channels.size());
                    m_transport.sendDeallocated(fblock, instance, channels);
                } else if (status == ROUTING_NO_CHANNEL) {
                    m_log.info(3, s_deallocNoChannel, fblock, instance);
                    m_transport.sendDeallocateFailed(fblock, instance, 2);
                } else {
                    m_log.info(3, s_deallocFailed, fblock, instance);
                    m_transport.sendDeallocateFailed(fblock, instance, 1);
                }
                m_pendingRequests.remove(0, 0);
            }
        }
    }
}

void CHBMOSTOverIPManager::onRouting(const CMoipRoutingEvent &event)
{
    switch (event.m_request) {
    case ALLOCATE:
        allocate(event);
        break;
    case DEALLOCATE:
        deallocate(event);
        break;
    case ALLOCATE_SUCCESS:
        m_log.warning(2, s_allocateSuccess);
        break;
    case ALLOCATE_FAILED:
        m_log.warning(2, s_allocateFailed);
        break;
    case DEALLOCATE_SUCCESS:
        m_log.warning(2, s_deallocateSuccess);
        break;
    case DEALLOCATE_FAILED:
        m_log.warning(2, s_deallocateFailed);
        break;
    }
}
