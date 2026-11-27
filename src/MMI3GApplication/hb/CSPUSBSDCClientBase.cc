/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN19CSPUSBSDCClientBaseC2EPv=0x089bd52c _ZN19CSPUSBSDCClientBaseD2Ev=0x089bd598 _ZN19CSPUSBSDCClientBaseD1Ev=0x089bd618 _ZN19CSPUSBSDCClientBaseD0Ev=0x089bd698 _ZThn16_N19CSPUSBSDCClientBaseD1Ev=0x089bd60c _ZThn16_N19CSPUSBSDCClientBaseD0Ev=0x089bd68c _ZThn16_N19CSPUSBSDCClientBase7notify1Ev=0x089bd850 _ZThn16_N19CSPUSBSDCClientBase7notify2Ev=0x089bd86c _ZTV19CSPUSBSDCClientBase=0x0971b728 _ZN18CHBClient_089be8c8C2Ev=0x089be8c8 _ZN18CHBClient_089be8c8D2Ev=0x089be8ec _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPUSBSDCClientBase.h"

extern const char sourceFile[] __asm__("s_0971b78c");

CSPUSBSDCClientBase::CSPUSBSDCClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPUSBSDCClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPUSBSDCClientBase::~CSPUSBSDCClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPUSBSDCClientBase::request(int id, bool start)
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

int CSPUSBSDCClientBase::vf3() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf4() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf5() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf6() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf7() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf8() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf10() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf11() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf12() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf13() { return hbNotSupported(); }
int CSPUSBSDCClientBase::vf14() { return hbNotSupported(); }
void CSPUSBSDCClientBase::notify1() {}
void CSPUSBSDCClientBase::notify2() {}
