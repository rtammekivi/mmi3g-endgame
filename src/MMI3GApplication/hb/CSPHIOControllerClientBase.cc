/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSPHIOControllerClientBaseC2EPv=0x0918090c _ZN26CSPHIOControllerClientBaseD2Ev=0x09180978 _ZN26CSPHIOControllerClientBaseD1Ev=0x091809f8 _ZN26CSPHIOControllerClientBaseD0Ev=0x09180a78 _ZThn16_N26CSPHIOControllerClientBaseD1Ev=0x091809ec _ZThn16_N26CSPHIOControllerClientBaseD0Ev=0x09180a6c _ZThn16_N26CSPHIOControllerClientBase7notify1Ev=0x09180b8c _ZThn16_N26CSPHIOControllerClientBase7notify2Ev=0x09180ba8 _ZTV26CSPHIOControllerClientBase=0x099d6bdc _ZN18CHBClient_09181a90C2Ev=0x09181a90 _ZN18CHBClient_09181a90D2Ev=0x09181ab4 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHIOControllerClientBase.h"

extern const char sourceFile[] __asm__("s_099d6c20");

CSPHIOControllerClientBase::CSPHIOControllerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHIOControllerClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHIOControllerClientBase::~CSPHIOControllerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHIOControllerClientBase::request(int id, bool start)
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

int CSPHIOControllerClientBase::vf3() { return hbNotSupported(); }
int CSPHIOControllerClientBase::vf4() { return hbNotSupported(); }
int CSPHIOControllerClientBase::vf5() { return hbNotSupported(); }
int CSPHIOControllerClientBase::vf6() { return hbNotSupported(); }
void CSPHIOControllerClientBase::notify1() {}
void CSPHIOControllerClientBase::notify2() {}
