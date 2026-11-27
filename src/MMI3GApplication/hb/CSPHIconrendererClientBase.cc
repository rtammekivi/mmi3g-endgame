/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSPHIconrendererClientBaseC2EPv=0x0905e1e0 _ZN26CSPHIconrendererClientBaseD2Ev=0x0905e24c _ZN26CSPHIconrendererClientBaseD1Ev=0x0905e2cc _ZN26CSPHIconrendererClientBaseD0Ev=0x0905e34c _ZThn16_N26CSPHIconrendererClientBaseD1Ev=0x0905e2c0 _ZThn16_N26CSPHIconrendererClientBaseD0Ev=0x0905e340 _ZThn16_N26CSPHIconrendererClientBase7notify1Ev=0x0905e454 _ZThn16_N26CSPHIconrendererClientBase7notify2Ev=0x0905e470 _ZTV26CSPHIconrendererClientBase=0x0998b114 _ZN18CHBClient_0905f48cC2Ev=0x0905f48c _ZN18CHBClient_0905f48cD2Ev=0x0905f4b0 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHIconrendererClientBase.h"

extern const char sourceFile[] __asm__("s_0998b164");

CSPHIconrendererClientBase::CSPHIconrendererClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHIconrendererClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHIconrendererClientBase::~CSPHIconrendererClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPHIconrendererClientBase::vf3() { return hbNotSupported(); }
int CSPHIconrendererClientBase::vf4() { return hbNotSupported(); }
int CSPHIconrendererClientBase::vf5() { return hbNotSupported(); }
int CSPHIconrendererClientBase::vf6() { return hbNotSupported(); }
int CSPHIconrendererClientBase::vf7() { return hbNotSupported(); }
int CSPHIconrendererClientBase::vf8() { return hbNotSupported(); }
int CSPHIconrendererClientBase::vf9() { return hbNotSupported(); }
void CSPHIconrendererClientBase::notify1() {}
void CSPHIconrendererClientBase::notify2() {}
