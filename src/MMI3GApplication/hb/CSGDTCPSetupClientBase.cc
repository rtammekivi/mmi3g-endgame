/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN22CSGDTCPSetupClientBaseC2EPv=0x0848c454 _ZN22CSGDTCPSetupClientBaseD2Ev=0x0848c4c0 _ZN22CSGDTCPSetupClientBaseD1Ev=0x0848c540 _ZN22CSGDTCPSetupClientBaseD0Ev=0x0848c5c0 _ZThn16_N22CSGDTCPSetupClientBaseD1Ev=0x0848c534 _ZThn16_N22CSGDTCPSetupClientBaseD0Ev=0x0848c5b4 _ZThn16_N22CSGDTCPSetupClientBase7notify1Ev=0x0848c760 _ZThn16_N22CSGDTCPSetupClientBase7notify2Ev=0x0848c77c _ZTV22CSGDTCPSetupClientBase=0x09523a08 _ZN18CHBClient_0848d0c0C2Ev=0x0848d0c0 _ZN18CHBClient_0848d0c0D2Ev=0x0848d0e4 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGDTCPSetupClientBase.h"

extern const char sourceFile[] __asm__("s_09523a68");

CSGDTCPSetupClientBase::CSGDTCPSetupClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGDTCPSetupClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGDTCPSetupClientBase::~CSGDTCPSetupClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGDTCPSetupClientBase::request(int id, bool start)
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

int CSGDTCPSetupClientBase::vf3() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf4() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf5() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf6() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf7() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf8() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf9() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf10() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf11() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf12() { return hbNotSupported(); }
int CSGDTCPSetupClientBase::vf13() { return hbNotSupported(); }
void CSGDTCPSetupClientBase::notify1() {}
void CSGDTCPSetupClientBase::notify2() {}
