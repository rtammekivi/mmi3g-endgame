/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN34CSGTelephonyDeviceDialUpClientBaseC2EPv=0x08fdcd0c _ZN34CSGTelephonyDeviceDialUpClientBaseD2Ev=0x08fdcd78 _ZN34CSGTelephonyDeviceDialUpClientBaseD1Ev=0x08fdcdf8 _ZN34CSGTelephonyDeviceDialUpClientBaseD0Ev=0x08fdce78 _ZThn16_N34CSGTelephonyDeviceDialUpClientBaseD1Ev=0x08fdcdec _ZThn16_N34CSGTelephonyDeviceDialUpClientBaseD0Ev=0x08fdce6c _ZThn16_N34CSGTelephonyDeviceDialUpClientBase7notify1Ev=0x08fdcfd0 _ZThn16_N34CSGTelephonyDeviceDialUpClientBase7notify2Ev=0x08fdcfec _ZTV34CSGTelephonyDeviceDialUpClientBase=0x0996fea4 _ZN18CHBClient_08fdd90cC2Ev=0x08fdd90c _ZN18CHBClient_08fdd90cD2Ev=0x08fdd930 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTelephonyDeviceDialUpClientBase.h"

extern const char sourceFile[] __asm__("s_0996ff04");

CSGTelephonyDeviceDialUpClientBase::CSGTelephonyDeviceDialUpClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTelephonyDeviceDialUpClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTelephonyDeviceDialUpClientBase::~CSGTelephonyDeviceDialUpClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGTelephonyDeviceDialUpClientBase::vf3() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf4() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf5() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf6() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf7() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf8() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf9() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf10() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf11() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf12() { return hbNotSupported(); }
int CSGTelephonyDeviceDialUpClientBase::vf13() { return hbNotSupported(); }
void CSGTelephonyDeviceDialUpClientBase::notify1() {}
void CSGTelephonyDeviceDialUpClientBase::notify2() {}
