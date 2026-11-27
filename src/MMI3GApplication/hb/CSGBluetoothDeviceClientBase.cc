/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSGBluetoothDeviceClientBaseC2EPv=0x08fd1608 _ZN28CSGBluetoothDeviceClientBaseD2Ev=0x08fd1674 _ZN28CSGBluetoothDeviceClientBaseD1Ev=0x08fd16f4 _ZN28CSGBluetoothDeviceClientBaseD0Ev=0x08fd1774 _ZThn16_N28CSGBluetoothDeviceClientBaseD1Ev=0x08fd16e8 _ZThn16_N28CSGBluetoothDeviceClientBaseD0Ev=0x08fd1768 _ZThn16_N28CSGBluetoothDeviceClientBase7notify1Ev=0x08fd1a2c _ZThn16_N28CSGBluetoothDeviceClientBase7notify2Ev=0x08fd1a48 _ZTV28CSGBluetoothDeviceClientBase=0x0996ee4c _ZN18CHBClient_0848b154C2Ev=0x0848b154 _ZN18CHBClient_0848b154D2Ev=0x0848b178 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGBluetoothDeviceClientBase.h"

extern const char sourceFile[] __asm__("s_0996eee4");

CSGBluetoothDeviceClientBase::CSGBluetoothDeviceClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGBluetoothDeviceClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGBluetoothDeviceClientBase::~CSGBluetoothDeviceClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGBluetoothDeviceClientBase::request(int id, bool start)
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

int CSGBluetoothDeviceClientBase::vf3() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf4() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf5() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf6() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf7() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf8() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf9() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf10() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf11() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf12() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf13() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf14() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf15() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf16() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf17() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf18() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf19() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf20() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf21() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf22() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf23() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf24() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf25() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf26() { return hbNotSupported(); }
int CSGBluetoothDeviceClientBase::vf27() { return hbNotSupported(); }
void CSGBluetoothDeviceClientBase::notify1() {}
void CSGBluetoothDeviceClientBase::notify2() {}
