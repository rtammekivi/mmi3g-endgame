/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN21CSPHStartupClientBaseC2EPv=0x0871d7c4 _ZN21CSPHStartupClientBaseD2Ev=0x0871d830 _ZN21CSPHStartupClientBaseD1Ev=0x0871d8b0 _ZN21CSPHStartupClientBaseD0Ev=0x0871d930 _ZThn16_N21CSPHStartupClientBaseD1Ev=0x0871d8a4 _ZThn16_N21CSPHStartupClientBaseD0Ev=0x0871d924 _ZThn16_N21CSPHStartupClientBase7notify1Ev=0x0871db34 _ZThn16_N21CSPHStartupClientBase7notify2Ev=0x0871db50 _ZTV21CSPHStartupClientBase=0x095d86fc _ZN18CHBClient_0871e548C2Ev=0x0871e548 _ZN18CHBClient_0871e548D2Ev=0x0871e56c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHStartupClientBase.h"

extern const char sourceFile[] __asm__("s_095d8770");

CSPHStartupClientBase::CSPHStartupClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHStartupClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHStartupClientBase::~CSPHStartupClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHStartupClientBase::request(int id, bool start)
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

int CSPHStartupClientBase::vf3() { return hbNotSupported(); }
int CSPHStartupClientBase::vf4() { return hbNotSupported(); }
int CSPHStartupClientBase::vf5() { return hbNotSupported(); }
int CSPHStartupClientBase::vf6() { return hbNotSupported(); }
int CSPHStartupClientBase::vf7() { return hbNotSupported(); }
int CSPHStartupClientBase::vf8() { return hbNotSupported(); }
int CSPHStartupClientBase::vf9() { return hbNotSupported(); }
int CSPHStartupClientBase::vf10() { return hbNotSupported(); }
int CSPHStartupClientBase::vf11() { return hbNotSupported(); }
int CSPHStartupClientBase::vf12() { return hbNotSupported(); }
int CSPHStartupClientBase::vf13() { return hbNotSupported(); }
int CSPHStartupClientBase::vf14() { return hbNotSupported(); }
int CSPHStartupClientBase::vf15() { return hbNotSupported(); }
int CSPHStartupClientBase::vf16() { return hbNotSupported(); }
int CSPHStartupClientBase::vf17() { return hbNotSupported(); }
int CSPHStartupClientBase::vf18() { return hbNotSupported(); }
void CSPHStartupClientBase::notify1() {}
void CSPHStartupClientBase::notify2() {}
