/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tracePhoneCalls __asm__("d_09cdb470");

struct CPhoneCallInfo {
    void clear() __asm__("FUN_08f7e088");

    int m_0[4];
    int m_resolved;
};

class CPhoneCallInfoList {
public:
    CPhoneCallInfo &operator[](int index) __asm__("FUN_08409614");

private:
    int m_0[4];
};

class CPhoneResolveStateList {
public:
    int &operator[](int index) __asm__("FUN_084095a8");

private:
    int m_0[4];
};

struct CPhoneCallNames {
    int m_0[4];
};

struct CPhoneCallsFunction {
    const CHBString &getText(const CPhoneCallNames &names, int callId) const __asm__("FUN_08c62308");
    const CHBString &getNumber(int callId) const { return getText(m_numbers, callId); }

    char m_0[434];
    unsigned char m_callCount;
    char m_1b3[440 - 435];
    CPhoneCallNames m_numbers;
};

class CPhoneCallsDevice {
public:
    CPhoneCallsFunction *getCallInfo() __asm__("FUN_08509e6c");
};

class CPhoneCallHandler {
public:
    void onCallInfo() __asm__("FUN_084132f8");

protected:
    int m_0[5];
    CPhoneCallsDevice *m_device;
    int m_18[(168 - 24) / 4];
    CPhoneResolveStateList m_resolveStates;
    CPhoneCallInfoList m_resolvedCalls;
};

class CPBTCallHandler : public CPhoneCallHandler {
public:
    void onCallInfo() __asm__("FUN_0840962c");
};

void CPBTCallHandler::onCallInfo()
{
    CHBTrace trace(&tracePhoneCalls);
    unsigned char i = 0;
    unsigned char count = m_device->getCallInfo()->m_callCount;
    for (; i < count; i++) {
        if (m_resolvedCalls[i].m_resolved != 0) {
            if (m_device->getCallInfo()->getNumber(i).length() == 0) {
                m_resolveStates[i] = 0;
                m_resolvedCalls[i].clear();
            }
        }
    }
    CPhoneCallHandler::onCallInfo();
}
