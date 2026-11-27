/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSGTmcCmdCtrlClientBaseC2EPv=0x080f1750 _ZN23CSGTmcCmdCtrlClientBaseD2Ev=0x080f17bc _ZN23CSGTmcCmdCtrlClientBaseD1Ev=0x080f183c _ZN23CSGTmcCmdCtrlClientBaseD0Ev=0x080f18bc _ZThn16_N23CSGTmcCmdCtrlClientBaseD1Ev=0x080f1830 _ZThn16_N23CSGTmcCmdCtrlClientBaseD0Ev=0x080f18b0 _ZThn16_N23CSGTmcCmdCtrlClientBase7notify1Ev=0x080f1aac _ZThn16_N23CSGTmcCmdCtrlClientBase7notify2Ev=0x080f1ac8 _ZTV23CSGTmcCmdCtrlClientBase=0x093e6abc _ZN18CHBClient_080f33e8C2Ev=0x080f33e8 _ZN18CHBClient_080f33e8D2Ev=0x080f340c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTmcCmdCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_093e6b2c");

CSGTmcCmdCtrlClientBase::CSGTmcCmdCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTmcCmdCtrlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTmcCmdCtrlClientBase::~CSGTmcCmdCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGTmcCmdCtrlClientBase::request(int id, bool start)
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

int CSGTmcCmdCtrlClientBase::vf3() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf4() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf5() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf6() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf7() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf8() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf9() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf10() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf11() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf12() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf13() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf14() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf15() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf16() { return hbNotSupported(); }
int CSGTmcCmdCtrlClientBase::vf17() { return hbNotSupported(); }
void CSGTmcCmdCtrlClientBase::notify1() {}
void CSGTmcCmdCtrlClientBase::notify2() {}
