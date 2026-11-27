/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CSPVCardClientBaseC2EPv=0x091c78a4 _ZN18CSPVCardClientBaseD2Ev=0x091c7910 _ZN18CSPVCardClientBaseD1Ev=0x091c7990 _ZN18CSPVCardClientBaseD0Ev=0x091c7a10 _ZThn16_N18CSPVCardClientBaseD1Ev=0x091c7984 _ZThn16_N18CSPVCardClientBaseD0Ev=0x091c7a04 _ZThn16_N18CSPVCardClientBase7notify1Ev=0x091c7b24 _ZThn16_N18CSPVCardClientBase7notify2Ev=0x091c7b40 _ZTV18CSPVCardClientBase=0x099db0a0 _ZN18CHBClient_091c88c4C2Ev=0x091c88c4 _ZN18CHBClient_091c88c4D2Ev=0x091c88e8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPVCardClientBase.h"

extern const char sourceFile[] __asm__("s_099db0e4");

CSPVCardClientBase::CSPVCardClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPVCardClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPVCardClientBase::~CSPVCardClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPVCardClientBase::request(int id, bool start)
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

int CSPVCardClientBase::vf3() { return hbNotSupported(); }
int CSPVCardClientBase::vf4() { return hbNotSupported(); }
int CSPVCardClientBase::vf5() { return hbNotSupported(); }
int CSPVCardClientBase::vf6() { return hbNotSupported(); }
void CSPVCardClientBase::notify1() {}
void CSPVCardClientBase::notify2() {}
