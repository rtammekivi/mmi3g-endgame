/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN37CSPHBluetoothPrioManagementClientBaseC2EPv=0x0913ad9c _ZN37CSPHBluetoothPrioManagementClientBaseD2Ev=0x0913ae08 _ZN37CSPHBluetoothPrioManagementClientBaseD1Ev=0x0913ae88 _ZN37CSPHBluetoothPrioManagementClientBaseD0Ev=0x0913af08 _ZThn16_N37CSPHBluetoothPrioManagementClientBaseD1Ev=0x0913ae7c _ZThn16_N37CSPHBluetoothPrioManagementClientBaseD0Ev=0x0913aefc _ZThn16_N37CSPHBluetoothPrioManagementClientBase7notify1Ev=0x0913b06c _ZThn16_N37CSPHBluetoothPrioManagementClientBase7notify2Ev=0x0913b088 _ZTV37CSPHBluetoothPrioManagementClientBase=0x099d2f88 _ZN18CHBClient_0913c34cC2Ev=0x0913c34c _ZN18CHBClient_0913c34cD2Ev=0x0913c370 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHBluetoothPrioManagementClientBase.h"

extern const char sourceFile[] __asm__("s_099d2fdc");

CSPHBluetoothPrioManagementClientBase::CSPHBluetoothPrioManagementClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHBluetoothPrioManagementClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHBluetoothPrioManagementClientBase::~CSPHBluetoothPrioManagementClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHBluetoothPrioManagementClientBase::request(int id, bool start)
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

int CSPHBluetoothPrioManagementClientBase::vf3() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf4() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf5() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf6() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf7() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf8() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf9() { return hbNotSupported(); }
int CSPHBluetoothPrioManagementClientBase::vf10() { return hbNotSupported(); }
void CSPHBluetoothPrioManagementClientBase::notify1() {}
void CSPHBluetoothPrioManagementClientBase::notify2() {}
