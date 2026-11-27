/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPHCallListsClientBaseC2EPv=0x091417e8 _ZN23CSPHCallListsClientBaseD2Ev=0x09141854 _ZN23CSPHCallListsClientBaseD1Ev=0x091418d4 _ZN23CSPHCallListsClientBaseD0Ev=0x09141954 _ZThn16_N23CSPHCallListsClientBaseD1Ev=0x091418c8 _ZThn16_N23CSPHCallListsClientBaseD0Ev=0x09141948 _ZThn16_N23CSPHCallListsClientBase7notify1Ev=0x09141b30 _ZThn16_N23CSPHCallListsClientBase7notify2Ev=0x09141b4c _ZTV23CSPHCallListsClientBase=0x099d36c0 _ZN18CHBClient_091433f0C2Ev=0x091433f0 _ZN18CHBClient_091433f0D2Ev=0x09143414 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHCallListsClientBase.h"

extern const char sourceFile[] __asm__("s_099d372c");

CSPHCallListsClientBase::CSPHCallListsClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHCallListsClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHCallListsClientBase::~CSPHCallListsClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHCallListsClientBase::request(int id, bool start)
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

int CSPHCallListsClientBase::vf3() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf4() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf5() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf6() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf7() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf8() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf9() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf10() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf11() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf12() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf13() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf14() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf15() { return hbNotSupported(); }
int CSPHCallListsClientBase::vf16() { return hbNotSupported(); }
void CSPHCallListsClientBase::notify1() {}
void CSPHCallListsClientBase::notify2() {}
