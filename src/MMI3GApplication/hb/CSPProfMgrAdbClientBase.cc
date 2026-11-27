/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPProfMgrAdbClientBaseC2EPv=0x091ce964 _ZN23CSPProfMgrAdbClientBaseD2Ev=0x091ce9d0 _ZN23CSPProfMgrAdbClientBaseD1Ev=0x091cea50 _ZN23CSPProfMgrAdbClientBaseD0Ev=0x091cead0 _ZThn16_N23CSPProfMgrAdbClientBaseD1Ev=0x091cea44 _ZThn16_N23CSPProfMgrAdbClientBaseD0Ev=0x091ceac4 _ZThn16_N23CSPProfMgrAdbClientBase7notify1Ev=0x091cece8 _ZThn16_N23CSPProfMgrAdbClientBase7notify2Ev=0x091ced04 _ZTV23CSPProfMgrAdbClientBase=0x099dba44 _ZN18CHBClient_091d03dcC2Ev=0x091d03dc _ZN18CHBClient_091d03dcD2Ev=0x091d0400 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPProfMgrAdbClientBase.h"

extern const char sourceFile[] __asm__("s_099dbabc");

CSPProfMgrAdbClientBase::CSPProfMgrAdbClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPProfMgrAdbClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPProfMgrAdbClientBase::~CSPProfMgrAdbClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPProfMgrAdbClientBase::request(int id, bool start)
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

int CSPProfMgrAdbClientBase::vf3() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf4() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf5() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf6() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf7() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf8() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf9() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf10() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf11() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf12() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf13() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf14() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf15() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf16() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf17() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf18() { return hbNotSupported(); }
int CSPProfMgrAdbClientBase::vf19() { return hbNotSupported(); }
void CSPProfMgrAdbClientBase::notify1() {}
void CSPProfMgrAdbClientBase::notify2() {}
