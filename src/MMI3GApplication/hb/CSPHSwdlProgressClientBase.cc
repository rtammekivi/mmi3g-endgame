/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSPHSwdlProgressClientBaseC2EPv=0x08725574 _ZN26CSPHSwdlProgressClientBaseD2Ev=0x087255e0 _ZN26CSPHSwdlProgressClientBaseD1Ev=0x08725660 _ZN26CSPHSwdlProgressClientBaseD0Ev=0x087256e0 _ZThn16_N26CSPHSwdlProgressClientBaseD1Ev=0x08725654 _ZThn16_N26CSPHSwdlProgressClientBaseD0Ev=0x087256d4 _ZThn16_N26CSPHSwdlProgressClientBase7notify1Ev=0x087258a8 _ZThn16_N26CSPHSwdlProgressClientBase7notify2Ev=0x087258c4 _ZTV26CSPHSwdlProgressClientBase=0x095d8fe0 _ZN18CHBClient_087272b4C2Ev=0x087272b4 _ZN18CHBClient_087272b4D2Ev=0x087272d8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHSwdlProgressClientBase.h"

extern const char sourceFile[] __asm__("s_095d9048");

CSPHSwdlProgressClientBase::CSPHSwdlProgressClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHSwdlProgressClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHSwdlProgressClientBase::~CSPHSwdlProgressClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHSwdlProgressClientBase::request(int id, bool start)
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

int CSPHSwdlProgressClientBase::vf3() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf4() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf5() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf6() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf7() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf8() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf9() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf10() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf11() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf12() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf13() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf14() { return hbNotSupported(); }
int CSPHSwdlProgressClientBase::vf15() { return hbNotSupported(); }
void CSPHSwdlProgressClientBase::notify1() {}
void CSPHSwdlProgressClientBase::notify2() {}
