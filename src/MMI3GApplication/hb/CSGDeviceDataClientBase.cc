/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSGDeviceDataClientBaseC2EPv=0x08fde958 _ZN23CSGDeviceDataClientBaseD2Ev=0x08fde9c4 _ZN23CSGDeviceDataClientBaseD1Ev=0x08fdea44 _ZN23CSGDeviceDataClientBaseD0Ev=0x08fdeac4 _ZThn16_N23CSGDeviceDataClientBaseD1Ev=0x08fdea38 _ZThn16_N23CSGDeviceDataClientBaseD0Ev=0x08fdeab8 _ZThn16_N23CSGDeviceDataClientBase7notify1Ev=0x08fdedb8 _ZThn16_N23CSGDeviceDataClientBase7notify2Ev=0x08fdedd4 _ZTV23CSGDeviceDataClientBase=0x099701a0 _ZN18CHBClient_084cf7c8C2Ev=0x084cf7c8 _ZN18CHBClient_084cf7c8D2Ev=0x084cf7ec _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGDeviceDataClientBase.h"

extern const char sourceFile[] __asm__("s_09970244");

CSGDeviceDataClientBase::CSGDeviceDataClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGDeviceDataClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGDeviceDataClientBase::~CSGDeviceDataClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGDeviceDataClientBase::request(int id, bool start)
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

int CSGDeviceDataClientBase::vf3() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf4() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf5() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf6() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf7() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf8() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf9() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf10() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf11() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf12() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf13() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf14() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf15() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf16() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf17() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf18() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf19() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf20() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf21() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf22() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf23() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf24() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf25() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf26() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf27() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf28() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf29() { return hbNotSupported(); }
int CSGDeviceDataClientBase::vf30() { return hbNotSupported(); }
void CSGDeviceDataClientBase::notify1() {}
void CSGDeviceDataClientBase::notify2() {}
