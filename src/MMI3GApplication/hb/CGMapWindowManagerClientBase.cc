/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CGMapWindowManagerClientBaseC2EPv=0x080d1434 _ZN28CGMapWindowManagerClientBaseD2Ev=0x080d14a0 _ZN28CGMapWindowManagerClientBaseD1Ev=0x080d1520 _ZN28CGMapWindowManagerClientBaseD0Ev=0x080d15a0 _ZThn16_N28CGMapWindowManagerClientBaseD1Ev=0x080d1514 _ZThn16_N28CGMapWindowManagerClientBaseD0Ev=0x080d1594 _ZThn16_N28CGMapWindowManagerClientBase7notify1Ev=0x080d1734 _ZThn16_N28CGMapWindowManagerClientBase7notify2Ev=0x080d1750 _ZTV28CGMapWindowManagerClientBase=0x093e2134 _ZN18CHBClient_080d217cC2Ev=0x080d217c _ZN18CHBClient_080d217cD2Ev=0x080d21a0 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CGMapWindowManagerClientBase.h"

extern const char sourceFile[] __asm__("s_093e21a0");

CGMapWindowManagerClientBase::CGMapWindowManagerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CGMapWindowManagerClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CGMapWindowManagerClientBase::~CGMapWindowManagerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CGMapWindowManagerClientBase::vf3() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf4() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf5() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf6() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf7() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf8() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf9() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf10() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf11() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf12() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf13() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf14() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf15() { return hbNotSupported(); }
int CGMapWindowManagerClientBase::vf16() { return hbNotSupported(); }
void CGMapWindowManagerClientBase::notify1() {}
void CGMapWindowManagerClientBase::notify2() {}
