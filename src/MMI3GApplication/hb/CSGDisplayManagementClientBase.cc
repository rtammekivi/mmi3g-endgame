/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN30CSGDisplayManagementClientBaseC2EPv=0x090812c4 _ZN30CSGDisplayManagementClientBaseD2Ev=0x09081330 _ZN30CSGDisplayManagementClientBaseD1Ev=0x090813b0 _ZN30CSGDisplayManagementClientBaseD0Ev=0x09081430 _ZThn16_N30CSGDisplayManagementClientBaseD1Ev=0x090813a4 _ZThn16_N30CSGDisplayManagementClientBaseD0Ev=0x09081424 _ZThn16_N30CSGDisplayManagementClientBase7notify1Ev=0x09081774 _ZThn16_N30CSGDisplayManagementClientBase7notify2Ev=0x09081790 _ZTV30CSGDisplayManagementClientBase=0x0998e81c _ZN18CHBClient_085f6238C2Ev=0x085f6238 _ZN18CHBClient_085f6238D2Ev=0x085f625c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGDisplayManagementClientBase.h"

extern const char sourceFile[] __asm__("s_0998e8d0");

CSGDisplayManagementClientBase::CSGDisplayManagementClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGDisplayManagementClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGDisplayManagementClientBase::~CSGDisplayManagementClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGDisplayManagementClientBase::request(int id, bool start)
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

int CSGDisplayManagementClientBase::vf3() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf4() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf5() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf6() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf7() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf8() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf9() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf10() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf11() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf12() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf13() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf14() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf15() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf16() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf17() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf18() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf19() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf20() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf21() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf22() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf23() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf24() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf25() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf26() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf27() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf28() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf29() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf30() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf31() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf32() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf33() { return hbNotSupported(); }
int CSGDisplayManagementClientBase::vf34() { return hbNotSupported(); }
void CSGDisplayManagementClientBase::notify1() {}
void CSGDisplayManagementClientBase::notify2() {}
