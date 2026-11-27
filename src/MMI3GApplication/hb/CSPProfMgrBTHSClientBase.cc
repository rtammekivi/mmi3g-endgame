/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSPProfMgrBTHSClientBaseC2EPv=0x091d0dd0 _ZN24CSPProfMgrBTHSClientBaseD2Ev=0x091d0e3c _ZN24CSPProfMgrBTHSClientBaseD1Ev=0x091d0ebc _ZN24CSPProfMgrBTHSClientBaseD0Ev=0x091d0f3c _ZThn16_N24CSPProfMgrBTHSClientBaseD1Ev=0x091d0eb0 _ZThn16_N24CSPProfMgrBTHSClientBaseD0Ev=0x091d0f30 _ZThn16_N24CSPProfMgrBTHSClientBase7notify1Ev=0x091d0ff4 _ZThn16_N24CSPProfMgrBTHSClientBase7notify2Ev=0x091d1010 _ZTV24CSPProfMgrBTHSClientBase=0x099dbcec _ZN18CHBClient_091d1d5cC2Ev=0x091d1d5c _ZN18CHBClient_091d1d5cD2Ev=0x091d1d80 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPProfMgrBTHSClientBase.h"

extern const char sourceFile[] __asm__("s_099dbd2c");

CSPProfMgrBTHSClientBase::CSPProfMgrBTHSClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPProfMgrBTHSClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPProfMgrBTHSClientBase::~CSPProfMgrBTHSClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPProfMgrBTHSClientBase::vf3() { return hbNotSupported(); }
int CSPProfMgrBTHSClientBase::vf4() { return hbNotSupported(); }
int CSPProfMgrBTHSClientBase::vf5() { return hbNotSupported(); }
void CSPProfMgrBTHSClientBase::notify1() {}
void CSPProfMgrBTHSClientBase::notify2() {}
