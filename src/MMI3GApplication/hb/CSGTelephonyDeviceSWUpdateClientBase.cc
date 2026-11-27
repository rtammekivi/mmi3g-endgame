/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN36CSGTelephonyDeviceSWUpdateClientBaseC2EPv=0x08fe2a20 _ZN36CSGTelephonyDeviceSWUpdateClientBaseD2Ev=0x08fe2a8c _ZN36CSGTelephonyDeviceSWUpdateClientBaseD1Ev=0x08fe2b0c _ZN36CSGTelephonyDeviceSWUpdateClientBaseD0Ev=0x08fe2b8c _ZThn16_N36CSGTelephonyDeviceSWUpdateClientBaseD1Ev=0x08fe2b00 _ZThn16_N36CSGTelephonyDeviceSWUpdateClientBaseD0Ev=0x08fe2b80 _ZThn16_N36CSGTelephonyDeviceSWUpdateClientBase7notify1Ev=0x08fe2d18 _ZThn16_N36CSGTelephonyDeviceSWUpdateClientBase7notify2Ev=0x08fe2d34 _ZTV36CSGTelephonyDeviceSWUpdateClientBase=0x0997071c _ZN18CHBClient_08fe3614C2Ev=0x08fe3614 _ZN18CHBClient_08fe3614D2Ev=0x08fe3638 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTelephonyDeviceSWUpdateClientBase.h"

extern const char sourceFile[] __asm__("s_09970778");

CSGTelephonyDeviceSWUpdateClientBase::CSGTelephonyDeviceSWUpdateClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTelephonyDeviceSWUpdateClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTelephonyDeviceSWUpdateClientBase::~CSGTelephonyDeviceSWUpdateClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGTelephonyDeviceSWUpdateClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

int CSGTelephonyDeviceSWUpdateClientBase::vf3() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf4() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf5() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf6() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf7() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf8() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf9() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf10() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf11() { return hbNotSupported(); }
int CSGTelephonyDeviceSWUpdateClientBase::vf12() { return hbNotSupported(); }
void CSGTelephonyDeviceSWUpdateClientBase::notify1() {}
void CSGTelephonyDeviceSWUpdateClientBase::notify2() {}
