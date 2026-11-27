/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN31CSPHDisplayManagementClientBaseC2EPv=0x09179cb4 _ZN31CSPHDisplayManagementClientBaseD2Ev=0x09179d20 _ZN31CSPHDisplayManagementClientBaseD1Ev=0x09179da0 _ZN31CSPHDisplayManagementClientBaseD0Ev=0x09179e20 _ZThn16_N31CSPHDisplayManagementClientBaseD1Ev=0x09179d94 _ZThn16_N31CSPHDisplayManagementClientBaseD0Ev=0x09179e14 _ZThn16_N31CSPHDisplayManagementClientBase7notify1Ev=0x0917a0f4 _ZThn16_N31CSPHDisplayManagementClientBase7notify2Ev=0x0917a110 _ZTV31CSPHDisplayManagementClientBase=0x099d614c _ZN18CHBClient_0917c008C2Ev=0x0917c008 _ZN18CHBClient_0917c008D2Ev=0x0917c02c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHDisplayManagementClientBase.h"

extern const char sourceFile[] __asm__("s_099d61f8");

CSPHDisplayManagementClientBase::CSPHDisplayManagementClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHDisplayManagementClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHDisplayManagementClientBase::~CSPHDisplayManagementClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPHDisplayManagementClientBase::vf3() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf4() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf5() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf6() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf7() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf8() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf9() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf10() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf11() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf12() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf13() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf14() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf15() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf16() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf17() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf18() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf19() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf20() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf21() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf22() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf23() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf24() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf25() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf26() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf27() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf28() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf29() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf30() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf31() { return hbNotSupported(); }
int CSPHDisplayManagementClientBase::vf32() { return hbNotSupported(); }
void CSPHDisplayManagementClientBase::notify1() {}
void CSPHDisplayManagementClientBase::notify2() {}
