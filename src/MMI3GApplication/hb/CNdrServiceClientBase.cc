/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN21CNdrServiceClientBaseC2EPv=0x0853f8ec _ZN21CNdrServiceClientBaseD2Ev=0x0853f958 _ZN21CNdrServiceClientBaseD1Ev=0x0853f9d8 _ZN21CNdrServiceClientBaseD0Ev=0x0853fa58 _ZThn16_N21CNdrServiceClientBaseD1Ev=0x0853f9cc _ZThn16_N21CNdrServiceClientBaseD0Ev=0x0853fa4c _ZThn16_N21CNdrServiceClientBase7notify1Ev=0x0853fb38 _ZThn16_N21CNdrServiceClientBase7notify2Ev=0x0853fb54 _ZTV21CNdrServiceClientBase=0x095543cc _ZN18CHBClient_08540374C2Ev=0x08540374 _ZN18CHBClient_08540374D2Ev=0x08540398 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CNdrServiceClientBase.h"

extern const char sourceFile[] __asm__("s_09554414");

CNdrServiceClientBase::CNdrServiceClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CNdrServiceClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CNdrServiceClientBase::~CNdrServiceClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CNdrServiceClientBase::vf3() { return hbNotSupported(); }
int CNdrServiceClientBase::vf4() { return hbNotSupported(); }
int CNdrServiceClientBase::vf5() { return hbNotSupported(); }
int CNdrServiceClientBase::vf6() { return hbNotSupported(); }
int CNdrServiceClientBase::vf7() { return hbNotSupported(); }
void CNdrServiceClientBase::notify1() {}
void CNdrServiceClientBase::notify2() {}
