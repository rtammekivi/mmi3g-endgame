/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN19CSPHOnOffClientBaseC2EPv=0x087682d0 _ZN19CSPHOnOffClientBaseD2Ev=0x0876833c _ZN19CSPHOnOffClientBaseD1Ev=0x087683bc _ZN19CSPHOnOffClientBaseD0Ev=0x0876843c _ZThn16_N19CSPHOnOffClientBaseD1Ev=0x087683b0 _ZThn16_N19CSPHOnOffClientBaseD0Ev=0x08768430 _ZThn16_N19CSPHOnOffClientBase7notify1Ev=0x08768618 _ZThn16_N19CSPHOnOffClientBase7notify2Ev=0x08768634 _ZTV19CSPHOnOffClientBase=0x095e5338 _ZN18CHBClient_08769010C2Ev=0x08769010 _ZN18CHBClient_08769010D2Ev=0x08769034 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHOnOffClientBase.h"

extern const char sourceFile[] __asm__("s_095e53a4");

CSPHOnOffClientBase::CSPHOnOffClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHOnOffClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHOnOffClientBase::~CSPHOnOffClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHOnOffClientBase::request(int id, bool start)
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

int CSPHOnOffClientBase::vf3() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf4() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf5() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf6() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf7() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf8() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf9() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf10() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf11() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf12() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf13() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf14() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf15() { return hbNotSupported(); }
int CSPHOnOffClientBase::vf16() { return hbNotSupported(); }
void CSPHOnOffClientBase::notify1() {}
void CSPHOnOffClientBase::notify2() {}
