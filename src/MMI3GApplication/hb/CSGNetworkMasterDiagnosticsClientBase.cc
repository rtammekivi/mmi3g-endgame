/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN37CSGNetworkMasterDiagnosticsClientBaseC2EPv=0x09373880 _ZN37CSGNetworkMasterDiagnosticsClientBaseD2Ev=0x093738ec _ZN37CSGNetworkMasterDiagnosticsClientBaseD1Ev=0x0937396c _ZN37CSGNetworkMasterDiagnosticsClientBaseD0Ev=0x093739ec _ZThn16_N37CSGNetworkMasterDiagnosticsClientBaseD1Ev=0x09373960 _ZThn16_N37CSGNetworkMasterDiagnosticsClientBaseD0Ev=0x093739e0 _ZThn16_N37CSGNetworkMasterDiagnosticsClientBase7notify1Ev=0x09373b78 _ZThn16_N37CSGNetworkMasterDiagnosticsClientBase7notify2Ev=0x09373b94 _ZTV37CSGNetworkMasterDiagnosticsClientBase=0x09a1a558 _ZN18CHBClient_0937433cC2Ev=0x0937433c _ZN18CHBClient_0937433cD2Ev=0x09374360 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGNetworkMasterDiagnosticsClientBase.h"

extern const char sourceFile[] __asm__("s_09a1a5b4");

CSGNetworkMasterDiagnosticsClientBase::CSGNetworkMasterDiagnosticsClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGNetworkMasterDiagnosticsClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGNetworkMasterDiagnosticsClientBase::~CSGNetworkMasterDiagnosticsClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGNetworkMasterDiagnosticsClientBase::request(int id, bool start)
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

int CSGNetworkMasterDiagnosticsClientBase::vf3() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf4() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf5() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf6() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf7() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf8() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf9() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf10() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf11() { return hbNotSupported(); }
int CSGNetworkMasterDiagnosticsClientBase::vf12() { return hbNotSupported(); }
void CSGNetworkMasterDiagnosticsClientBase::notify1() {}
void CSGNetworkMasterDiagnosticsClientBase::notify2() {}
