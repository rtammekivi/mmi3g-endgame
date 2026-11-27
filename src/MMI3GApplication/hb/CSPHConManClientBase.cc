/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN20CSPHConManClientBaseC2EPv=0x09166c64 _ZN20CSPHConManClientBaseD2Ev=0x09166cd0 _ZN20CSPHConManClientBaseD1Ev=0x09166d50 _ZN20CSPHConManClientBaseD0Ev=0x09166dd0 _ZThn16_N20CSPHConManClientBaseD1Ev=0x09166d44 _ZThn16_N20CSPHConManClientBaseD0Ev=0x09166dc4 _ZThn16_N20CSPHConManClientBase7notify1Ev=0x09166e88 _ZThn16_N20CSPHConManClientBase7notify2Ev=0x09166ea4 _ZTV20CSPHConManClientBase=0x099d4fe4 _ZN18CHBClient_09167a98C2Ev=0x09167a98 _ZN18CHBClient_09167a98D2Ev=0x09167abc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHConManClientBase.h"

extern const char sourceFile[] __asm__("s_099d5024");

CSPHConManClientBase::CSPHConManClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHConManClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHConManClientBase::~CSPHConManClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPHConManClientBase::vf3() { return hbNotSupported(); }
int CSPHConManClientBase::vf4() { return hbNotSupported(); }
int CSPHConManClientBase::vf5() { return hbNotSupported(); }
void CSPHConManClientBase::notify1() {}
void CSPHConManClientBase::notify2() {}
