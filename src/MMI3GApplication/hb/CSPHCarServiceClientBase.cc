/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSPHCarServiceClientBaseC2EPv=0x0916012c _ZN24CSPHCarServiceClientBaseD2Ev=0x09160198 _ZN24CSPHCarServiceClientBaseD1Ev=0x09160218 _ZN24CSPHCarServiceClientBaseD0Ev=0x09160298 _ZThn16_N24CSPHCarServiceClientBaseD1Ev=0x0916020c _ZThn16_N24CSPHCarServiceClientBaseD0Ev=0x0916028c _ZThn16_N24CSPHCarServiceClientBase7notify1Ev=0x09160578 _ZThn16_N24CSPHCarServiceClientBase7notify2Ev=0x09160594 _ZTV24CSPHCarServiceClientBase=0x099d4a44 _ZN18CHBClient_09162c38C2Ev=0x09162c38 _ZN18CHBClient_09162c38D2Ev=0x09162c5c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHCarServiceClientBase.h"

extern const char sourceFile[] __asm__("s_099d4ae4");

CSPHCarServiceClientBase::CSPHCarServiceClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHCarServiceClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHCarServiceClientBase::~CSPHCarServiceClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHCarServiceClientBase::request(int id, bool start)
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

int CSPHCarServiceClientBase::vf3() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf4() { return hbNotSupported(); }
void CSPHCarServiceClientBase::onVINUpdate(const CVehicleIdentificationNumber &, const int &) { hbNotSupported(); }
int CSPHCarServiceClientBase::vf6() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf7() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf8() { return hbNotSupported(); }
void CSPHCarServiceClientBase::onClampSignalUpdate(const int &, const int &) { hbNotSupported(); }
int CSPHCarServiceClientBase::vf10() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf11() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf12() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf13() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf14() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf15() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf16() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf17() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf18() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf19() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf20() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf21() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf22() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf23() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf24() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf25() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf26() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf27() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf28() { return hbNotSupported(); }
int CSPHCarServiceClientBase::vf29() { return hbNotSupported(); }
void CSPHCarServiceClientBase::notify1() {}
void CSPHCarServiceClientBase::notify2() {}
