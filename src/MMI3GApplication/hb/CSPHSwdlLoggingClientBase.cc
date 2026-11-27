/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CSPHSwdlLoggingClientBaseC2EPv=0x087229b0 _ZN25CSPHSwdlLoggingClientBaseD2Ev=0x08722a1c _ZN25CSPHSwdlLoggingClientBaseD1Ev=0x08722a9c _ZN25CSPHSwdlLoggingClientBaseD0Ev=0x08722b1c _ZThn16_N25CSPHSwdlLoggingClientBaseD1Ev=0x08722a90 _ZThn16_N25CSPHSwdlLoggingClientBaseD0Ev=0x08722b10 _ZThn16_N25CSPHSwdlLoggingClientBase7notify1Ev=0x08722c90 _ZThn16_N25CSPHSwdlLoggingClientBase7notify2Ev=0x08722cac _ZTV25CSPHSwdlLoggingClientBase=0x095d8ce0 _ZN18CHBClient_08724620C2Ev=0x08724620 _ZN18CHBClient_08724620D2Ev=0x08724644 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHSwdlLoggingClientBase.h"

extern const char sourceFile[] __asm__("s_095d8d44");

CSPHSwdlLoggingClientBase::CSPHSwdlLoggingClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHSwdlLoggingClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHSwdlLoggingClientBase::~CSPHSwdlLoggingClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPHSwdlLoggingClientBase::vf3() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf4() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf5() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf6() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf7() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf8() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf10() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf11() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf12() { return hbNotSupported(); }
int CSPHSwdlLoggingClientBase::vf14() { return hbNotSupported(); }
void CSPHSwdlLoggingClientBase::notify1() {}
void CSPHSwdlLoggingClientBase::notify2() {}
