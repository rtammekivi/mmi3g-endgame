/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CSPHSMSClientBaseC2EPv=0x091a6264 _ZN17CSPHSMSClientBaseD2Ev=0x091a62d0 _ZN17CSPHSMSClientBaseD1Ev=0x091a6350 _ZN17CSPHSMSClientBaseD0Ev=0x091a63d0 _ZThn16_N17CSPHSMSClientBaseD1Ev=0x091a6344 _ZThn16_N17CSPHSMSClientBaseD0Ev=0x091a63c4 _ZThn16_N17CSPHSMSClientBase7notify1Ev=0x091a66ec _ZThn16_N17CSPHSMSClientBase7notify2Ev=0x091a6708 _ZTV17CSPHSMSClientBase=0x099d93d4 _ZN18CHBClient_091a8db4C2Ev=0x091a8db4 _ZN18CHBClient_091a8db4D2Ev=0x091a8dd8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHSMSClientBase.h"

extern const char sourceFile[] __asm__("s_099d9480");

CSPHSMSClientBase::CSPHSMSClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHSMSClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHSMSClientBase::~CSPHSMSClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHSMSClientBase::request(int id, bool start)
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

int CSPHSMSClientBase::vf3() { return hbNotSupported(); }
int CSPHSMSClientBase::vf4() { return hbNotSupported(); }
int CSPHSMSClientBase::vf5() { return hbNotSupported(); }
int CSPHSMSClientBase::vf6() { return hbNotSupported(); }
int CSPHSMSClientBase::vf7() { return hbNotSupported(); }
int CSPHSMSClientBase::vf8() { return hbNotSupported(); }
int CSPHSMSClientBase::vf9() { return hbNotSupported(); }
int CSPHSMSClientBase::vf10() { return hbNotSupported(); }
int CSPHSMSClientBase::vf11() { return hbNotSupported(); }
int CSPHSMSClientBase::vf12() { return hbNotSupported(); }
int CSPHSMSClientBase::vf13() { return hbNotSupported(); }
int CSPHSMSClientBase::vf14() { return hbNotSupported(); }
int CSPHSMSClientBase::vf15() { return hbNotSupported(); }
int CSPHSMSClientBase::vf16() { return hbNotSupported(); }
int CSPHSMSClientBase::vf17() { return hbNotSupported(); }
int CSPHSMSClientBase::vf18() { return hbNotSupported(); }
int CSPHSMSClientBase::vf19() { return hbNotSupported(); }
int CSPHSMSClientBase::vf20() { return hbNotSupported(); }
int CSPHSMSClientBase::vf21() { return hbNotSupported(); }
int CSPHSMSClientBase::vf22() { return hbNotSupported(); }
int CSPHSMSClientBase::vf23() { return hbNotSupported(); }
int CSPHSMSClientBase::vf24() { return hbNotSupported(); }
int CSPHSMSClientBase::vf25() { return hbNotSupported(); }
int CSPHSMSClientBase::vf26() { return hbNotSupported(); }
int CSPHSMSClientBase::vf27() { return hbNotSupported(); }
int CSPHSMSClientBase::vf28() { return hbNotSupported(); }
int CSPHSMSClientBase::vf29() { return hbNotSupported(); }
int CSPHSMSClientBase::vf30() { return hbNotSupported(); }
int CSPHSMSClientBase::vf31() { return hbNotSupported(); }
int CSPHSMSClientBase::vf32() { return hbNotSupported(); }
void CSPHSMSClientBase::notify1() {}
void CSPHSMSClientBase::notify2() {}
