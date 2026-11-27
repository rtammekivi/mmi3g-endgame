/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN29CSPHPowerManagementClientBaseC2EPv=0x0919c984 _ZN29CSPHPowerManagementClientBaseD2Ev=0x0919c9f0 _ZN29CSPHPowerManagementClientBaseD1Ev=0x0919ca70 _ZN29CSPHPowerManagementClientBaseD0Ev=0x0919caf0 _ZThn16_N29CSPHPowerManagementClientBaseD1Ev=0x0919ca64 _ZThn16_N29CSPHPowerManagementClientBaseD0Ev=0x0919cae4 _ZThn16_N29CSPHPowerManagementClientBase7notify1Ev=0x0919cc18 _ZThn16_N29CSPHPowerManagementClientBase7notify2Ev=0x0919cc34 _ZTV29CSPHPowerManagementClientBase=0x099d8898 _ZN18CHBClient_0919d900C2Ev=0x0919d900 _ZN18CHBClient_0919d900D2Ev=0x0919d924 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHPowerManagementClientBase.h"

extern const char sourceFile[] __asm__("s_099d88e0");

CSPHPowerManagementClientBase::CSPHPowerManagementClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHPowerManagementClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHPowerManagementClientBase::~CSPHPowerManagementClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHPowerManagementClientBase::request(int id, bool start)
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

int CSPHPowerManagementClientBase::vf3() { return hbNotSupported(); }
int CSPHPowerManagementClientBase::vf4() { return hbNotSupported(); }
int CSPHPowerManagementClientBase::vf5() { return hbNotSupported(); }
int CSPHPowerManagementClientBase::vf6() { return hbNotSupported(); }
int CSPHPowerManagementClientBase::vf7() { return hbNotSupported(); }
void CSPHPowerManagementClientBase::notify1() {}
void CSPHPowerManagementClientBase::notify2() {}
