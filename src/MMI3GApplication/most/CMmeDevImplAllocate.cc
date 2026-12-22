/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo allocateInfo __asm__("d_09cf6844");
extern const CHBTraceInfo deallocateInfo __asm__("d_09cf67a8");
extern const char allocateText[] __asm__("d_095daac8");
extern const char deallocateText[] __asm__("d_095dab10");
extern const char headphoneText[] __asm__("d_095daaf8");

class CAllocateResult {
public:
    unsigned char source() const __asm__("FUN_08e3fea4");
    int setSource(unsigned char source) __asm__("FUN_08e3fec0");
    int send() __asm__("FUN_08099b1a");

private:
    int m_0[118];
};

class CDeallocateResult {
public:
    unsigned char source() const __asm__("FUN_08e401e8");
    int setSource(unsigned char source) __asm__("FUN_08e40204");
    int send() __asm__("FUN_08099b1a");
};

class CAudioDevice {
public:
    int m_0[158];
    CAllocateResult m_632;
    CDeallocateResult m_1104;
};

class CSyncController {
public:
    void allocated(void *device, const CAllocateResult &result) __asm__("FUN_081c8724");
    void deallocated(void *device, const CDeallocateResult &result) __asm__("FUN_081c87a8");

private:
    int m_0[115];
};

class CDTCPCommunication {
public:
    void channelAllocation(unsigned char source, bool allocated) __asm__("FUN_0873d728");
};

class CMmeDevImpl {
public:
    void onAllocateSTARTRESULT(void *device, const CAllocateResult &result) __asm__("FUN_0873a3a0");
    void onDeAllocateSTARTRESULT(void *device, const CDeallocateResult &result) __asm__("FUN_0873a490");

private:
    int m_0[32];
    CSyncController m_128;
    unsigned char m_588;
    int m_592;
    CAudioDevice *m_596;
    int m_600[8];
    CDTCPCommunication m_632;
};

void CMmeDevImpl::onAllocateSTARTRESULT(void *device, const CAllocateResult &result)
{
    CHBTrace trace(&allocateInfo);
    if (trace.isEnabled(64))
        trace.debug(allocateText, result.source());
    m_588 = result.source();
    m_632.channelAllocation(m_588, true);
    if (m_588 == 9) {
        trace.info(headphoneText);
        CAllocateResult &headphone = m_596->m_632;
        headphone.setSource(m_588);
        headphone.send();
    } else {
        m_128.allocated(device, result);
    }
}

void CMmeDevImpl::onDeAllocateSTARTRESULT(void *device, const CDeallocateResult &result)
{
    CHBTrace trace(&deallocateInfo);
    if (trace.isEnabled(64))
        trace.debug(deallocateText, result.source());
    m_588 = result.source();
    m_632.channelAllocation(m_588, false);
    if (m_588 == 9) {
        trace.info(headphoneText);
        CDeallocateResult &headphone = m_596->m_1104;
        headphone.setSource(m_588);
        headphone.send();
    } else {
        m_128.deallocated(device, result);
    }
}
