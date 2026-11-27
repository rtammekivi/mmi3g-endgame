/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPSwdlConfigClientBaseC2EPv=0x08607ddc _ZN23CSPSwdlConfigClientBaseD2Ev=0x08607e48 _ZN23CSPSwdlConfigClientBaseD1Ev=0x08607ec8 _ZN23CSPSwdlConfigClientBaseD0Ev=0x08607f48 _ZThn16_N23CSPSwdlConfigClientBaseD1Ev=0x08607ebc _ZThn16_N23CSPSwdlConfigClientBaseD0Ev=0x08607f3c _ZThn16_N23CSPSwdlConfigClientBase7notify1Ev=0x086080d4 _ZThn16_N23CSPSwdlConfigClientBase7notify2Ev=0x086080f0 _ZTV23CSPSwdlConfigClientBase=0x095a4eb0 _ZN18CHBClient_08608d14C2Ev=0x08608d14 _ZN18CHBClient_08608d14D2Ev=0x08608d38 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSwdlConfigClientBase.h"

extern const char sourceFile[] __asm__("s_095a4f0c");

CSPSwdlConfigClientBase::CSPSwdlConfigClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPSwdlConfigClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSwdlConfigClientBase::~CSPSwdlConfigClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPSwdlConfigClientBase::request(int id, bool start)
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

int CSPSwdlConfigClientBase::vf3() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf4() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf5() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf6() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf7() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf8() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf9() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf10() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf11() { return hbNotSupported(); }
int CSPSwdlConfigClientBase::vf12() { return hbNotSupported(); }
void CSPSwdlConfigClientBase::notify1() {}
void CSPSwdlConfigClientBase::notify2() {}
