/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGAllocLogDevCtrl.h"

extern const char processExtDeallocateErrorText[] __asm__("d_0998011c");
extern const char processExtDeallocateErrorCodeText[] __asm__("d_09980150");
extern const char processExtDeallocateErrorUnexpectedText[] __asm__("d_09980184");
extern const char processExtDeallocateErrorCorruptText[] __asm__("d_099801b0");
extern const char processDeallocateErrorText[] __asm__("d_09980224");
extern const char processDeallocateErrorCodeText[] __asm__("d_09980258");
extern const char processDeallocateErrorUnexpectedText[] __asm__("d_09980288");
extern const char processDeallocateErrorCorruptText[] __asm__("d_099802b4");
extern const char processExtAllocateErrorText[] __asm__("d_09980438");
extern const char processExtAllocateErrorCodeText[] __asm__("d_0998046c");
extern const char processExtAllocateErrorUnexpectedText[] __asm__("d_0998049c");
extern const char processExtAllocateErrorCorruptText[] __asm__("d_099804c8");
extern const char processAllocateErrorText[] __asm__("d_099804fc");
extern const char processAllocateErrorCodeText[] __asm__("d_0998052c");
extern const char processAllocateErrorUnexpectedText[] __asm__("d_0998055c");
extern const char processAllocateErrorCorruptText[] __asm__("d_09980584");

void CGAllocLogDevCtrl::processExtDeallocateError(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.error(processExtDeallocateErrorText, m_address, m_source);
    if (m_extDeallocate->isErrorPending()) {
        unsigned char code = m_extDeallocate->errorCode();
        CMostPayload data = m_extDeallocate->errorData();
        trace.error(processExtDeallocateErrorCodeText, code);
        m_extDeallocate->clear();
        if (m_retries <= deallocateErrorRetries(code, data) || m_retries <= maxRetries(code, data)) {
            raiseExtDeallocate(m_client, m_source, m_net, m_instance);
        } else if (m_client) {
            unsigned short device = m_device->m_66;
            m_diagnostics->deallocateFailed(code, data, device, m_address >> 8, (unsigned char)m_address, m_source);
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
        } else {
            trace.error(processExtDeallocateErrorUnexpectedText);
        }
    } else {
        hbAssertFailed(905, allocateCtrlFile);
        trace.error(processExtDeallocateErrorCorruptText);
    }
}

void CGAllocLogDevCtrl::processDeallocateError(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.error(processDeallocateErrorText, m_address, m_source);
    if (m_deallocate->isErrorPending()) {
        unsigned char code = m_deallocate->errorCode();
        CMostPayload data = m_deallocate->errorData();
        trace.error(processDeallocateErrorCodeText, code);
        m_deallocate->clear();
        if (m_retries <= deallocateErrorRetries(code, data) || m_retries <= maxRetries(code, data)) {
            raiseDeallocate(m_client, m_source, 2);
        } else if (m_client) {
            unsigned short device = m_device->m_66;
            m_diagnostics->deallocateFailed(code, data, device, m_address >> 8, (unsigned char)m_address, m_source);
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
        } else {
            trace.error(processDeallocateErrorUnexpectedText);
        }
    } else {
        hbAssertFailed(849, allocateCtrlFile);
        trace.error(processDeallocateErrorCorruptText);
    }
}

void CGAllocLogDevCtrl::processExtAllocateError(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.error(processExtAllocateErrorText, m_address, m_source);
    if (m_extAllocate->isErrorPending()) {
        unsigned char code = m_extAllocate->errorCode();
        CMostPayload data = m_extAllocate->errorData();
        trace.error(processExtAllocateErrorCodeText, code);
        m_extAllocate->clear();
        if (m_retries <= allocateErrorRetries(code, data) || m_retries <= maxRetries(code, data)) {
            raiseExtAllocate(m_client, m_source, m_net, m_instance);
        } else if (m_client) {
            unsigned short device = m_device->m_66;
            m_diagnostics->allocateFailed(code, data, device, m_address >> 8, (unsigned char)m_address, m_source);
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
        } else {
            trace.error(processExtAllocateErrorUnexpectedText);
        }
    } else {
        hbAssertFailed(790, allocateCtrlFile);
        trace.error(processExtAllocateErrorCorruptText);
    }
}

void CGAllocLogDevCtrl::processAllocateError(const CLogDevEvent &)
{
    CHBTrace trace(&allocateCtrlInfo);
    trace.error(processAllocateErrorText, m_address, m_source);
    if (m_allocate->isErrorPending()) {
        unsigned char code = m_allocate->errorCode();
        CMostPayload data = m_allocate->errorData();
        trace.error(processAllocateErrorCodeText, code);
        m_allocate->clear();
        if (m_retries <= allocateErrorRetries(code, data) || m_retries <= maxRetries(code, data)) {
            raiseAllocate(m_client, m_source, 2);
        } else if (m_client) {
            unsigned short device = m_device->m_66;
            m_diagnostics->allocateFailed(code, data, device, m_address >> 8, (unsigned char)m_address, m_source);
            CSourceAllocateClient *client = m_client;
            unsigned char source = m_source;
            int type = allocateNetType(m_net);
            m_client = 0;
            m_source = 0;
            m_pending = PENDING_NONE;
            m_net = 0;
            unsigned char instance = this->device() >> 12;
            unsigned char delay = m_allocate->m_delay.value();
            client->allocateResult(m_address, type, instance, source, CChannelList(), delay, 0);
        } else {
            trace.error(processAllocateErrorUnexpectedText);
        }
    } else {
        hbAssertFailed(733, allocateCtrlFile);
        trace.error(processAllocateErrorCorruptText);
    }
}
