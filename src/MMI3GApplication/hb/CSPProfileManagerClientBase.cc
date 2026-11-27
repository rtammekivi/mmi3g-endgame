/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN27CSPProfileManagerClientBaseC2EPv=0x091cc6fc _ZN27CSPProfileManagerClientBaseD2Ev=0x091cc768 _ZN27CSPProfileManagerClientBaseD1Ev=0x091cc7e8 _ZN27CSPProfileManagerClientBaseD0Ev=0x091cc868 _ZThn16_N27CSPProfileManagerClientBaseD1Ev=0x091cc7dc _ZThn16_N27CSPProfileManagerClientBaseD0Ev=0x091cc85c _ZThn16_N27CSPProfileManagerClientBase7notify1Ev=0x091cc9d4 _ZThn16_N27CSPProfileManagerClientBase7notify2Ev=0x091cc9f0 _ZTV27CSPProfileManagerClientBase=0x099db76c _ZN18CHBClient_091cde04C2Ev=0x091cde04 _ZN18CHBClient_091cde04D2Ev=0x091cde28 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPProfileManagerClientBase.h"

extern const char sourceFile[] __asm__("s_099db7d0");

CSPProfileManagerClientBase::CSPProfileManagerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPProfileManagerClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPProfileManagerClientBase::~CSPProfileManagerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPProfileManagerClientBase::vf3() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf4() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf5() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf6() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf7() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf8() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf9() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf10() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf11() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf12() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf13() { return hbNotSupported(); }
int CSPProfileManagerClientBase::vf14() { return hbNotSupported(); }
void CSPProfileManagerClientBase::notify1() {}
void CSPProfileManagerClientBase::notify2() {}
