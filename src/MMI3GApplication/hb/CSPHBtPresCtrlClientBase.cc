/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSPHBtPresCtrlClientBaseC2EPv=0x09138264 _ZN24CSPHBtPresCtrlClientBaseD2Ev=0x091382d0 _ZN24CSPHBtPresCtrlClientBaseD1Ev=0x09138350 _ZN24CSPHBtPresCtrlClientBaseD0Ev=0x091383d0 _ZThn16_N24CSPHBtPresCtrlClientBaseD1Ev=0x09138344 _ZThn16_N24CSPHBtPresCtrlClientBaseD0Ev=0x091383c4 _ZThn16_N24CSPHBtPresCtrlClientBase7notify1Ev=0x09138618 _ZThn16_N24CSPHBtPresCtrlClientBase7notify2Ev=0x09138634 _ZTV24CSPHBtPresCtrlClientBase=0x099d2c7c _ZN18CHBClient_0913a1e8C2Ev=0x0913a1e8 _ZN18CHBClient_0913a1e8D2Ev=0x0913a20c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHBtPresCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_099d2d0c");

CSPHBtPresCtrlClientBase::CSPHBtPresCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHBtPresCtrlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHBtPresCtrlClientBase::~CSPHBtPresCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPHBtPresCtrlClientBase::vf3() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf4() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf5() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf6() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf7() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf8() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf9() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf10() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf11() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf12() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf13() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf14() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf15() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf16() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf17() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf18() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf19() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf20() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf21() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf22() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf23() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf24() { return hbNotSupported(); }
int CSPHBtPresCtrlClientBase::vf25() { return hbNotSupported(); }
void CSPHBtPresCtrlClientBase::notify1() {}
void CSPHBtPresCtrlClientBase::notify2() {}
