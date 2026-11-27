/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN34CSPPhonebookDownloadCtrlClientBaseC2EPv=0x091ca6b4 _ZN34CSPPhonebookDownloadCtrlClientBaseD2Ev=0x091ca720 _ZN34CSPPhonebookDownloadCtrlClientBaseD1Ev=0x091ca7a0 _ZN34CSPPhonebookDownloadCtrlClientBaseD0Ev=0x091ca820 _ZThn16_N34CSPPhonebookDownloadCtrlClientBaseD1Ev=0x091ca794 _ZThn16_N34CSPPhonebookDownloadCtrlClientBaseD0Ev=0x091ca814 _ZThn16_N34CSPPhonebookDownloadCtrlClientBase7notify1Ev=0x091ca9d4 _ZThn16_N34CSPPhonebookDownloadCtrlClientBase7notify2Ev=0x091ca9f0 _ZTV34CSPPhonebookDownloadCtrlClientBase=0x099db488 _ZN18CHBClient_091cbd28C2Ev=0x091cbd28 _ZN18CHBClient_091cbd28D2Ev=0x091cbd4c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPPhonebookDownloadCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_099db4ec");

CSPPhonebookDownloadCtrlClientBase::CSPPhonebookDownloadCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPPhonebookDownloadCtrlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPPhonebookDownloadCtrlClientBase::~CSPPhonebookDownloadCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPPhonebookDownloadCtrlClientBase::request(int id, bool start)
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

int CSPPhonebookDownloadCtrlClientBase::vf3() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf4() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf5() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf6() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf7() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf8() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf9() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf10() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf11() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf12() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf13() { return hbNotSupported(); }
int CSPPhonebookDownloadCtrlClientBase::vf14() { return hbNotSupported(); }
void CSPPhonebookDownloadCtrlClientBase::notify1() {}
void CSPPhonebookDownloadCtrlClientBase::notify2() {}
