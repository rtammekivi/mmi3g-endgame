/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN22CSGTmcWndCmdClientBaseC2EPv=0x08d5ead0 _ZN22CSGTmcWndCmdClientBaseD2Ev=0x08d5eb3c _ZN22CSGTmcWndCmdClientBaseD1Ev=0x08d5ebbc _ZN22CSGTmcWndCmdClientBaseD0Ev=0x08d5ec3c _ZThn16_N22CSGTmcWndCmdClientBaseD1Ev=0x08d5ebb0 _ZThn16_N22CSGTmcWndCmdClientBaseD0Ev=0x08d5ec30 _ZThn16_N22CSGTmcWndCmdClientBase7notify1Ev=0x08d5ee54 _ZThn16_N22CSGTmcWndCmdClientBase7notify2Ev=0x08d5ee70 _ZTV22CSGTmcWndCmdClientBase=0x0983bb1c _ZN18CHBClient_08d5f9f8C2Ev=0x08d5f9f8 _ZN18CHBClient_08d5f9f8D2Ev=0x08d5fa1c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTmcWndCmdClientBase.h"

extern const char sourceFile[] __asm__("s_0983bb94");

CSGTmcWndCmdClientBase::CSGTmcWndCmdClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTmcWndCmdClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTmcWndCmdClientBase::~CSGTmcWndCmdClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGTmcWndCmdClientBase::request(int id, bool start)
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

int CSGTmcWndCmdClientBase::vf3() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf4() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf5() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf6() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf7() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf8() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf9() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf10() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf11() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf12() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf13() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf14() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf15() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf16() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf17() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf18() { return hbNotSupported(); }
int CSGTmcWndCmdClientBase::vf19() { return hbNotSupported(); }
void CSGTmcWndCmdClientBase::notify1() {}
void CSGTmcWndCmdClientBase::notify2() {}
