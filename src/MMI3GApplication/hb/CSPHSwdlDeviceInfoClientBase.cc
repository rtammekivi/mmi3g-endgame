/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSPHSwdlDeviceInfoClientBaseC2EPv=0x0871ef48 _ZN28CSPHSwdlDeviceInfoClientBaseD2Ev=0x0871efb4 _ZN28CSPHSwdlDeviceInfoClientBaseD1Ev=0x0871f034 _ZN28CSPHSwdlDeviceInfoClientBaseD0Ev=0x0871f0b4 _ZThn16_N28CSPHSwdlDeviceInfoClientBaseD1Ev=0x0871f028 _ZThn16_N28CSPHSwdlDeviceInfoClientBaseD0Ev=0x0871f0a8 _ZThn16_N28CSPHSwdlDeviceInfoClientBase7notify1Ev=0x0871f3d0 _ZThn16_N28CSPHSwdlDeviceInfoClientBase7notify2Ev=0x0871f3ec _ZTV28CSPHSwdlDeviceInfoClientBase=0x095d88e8 _ZN18CHBClient_08721ae4C2Ev=0x08721ae4 _ZN18CHBClient_08721ae4D2Ev=0x08721b08 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHSwdlDeviceInfoClientBase.h"

extern const char sourceFile[] __asm__("s_095d8994");

CSPHSwdlDeviceInfoClientBase::CSPHSwdlDeviceInfoClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHSwdlDeviceInfoClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHSwdlDeviceInfoClientBase::~CSPHSwdlDeviceInfoClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHSwdlDeviceInfoClientBase::request(int id, bool start)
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

int CSPHSwdlDeviceInfoClientBase::vf3() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf4() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf5() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf6() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf7() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf8() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf9() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf10() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf11() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf12() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf13() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf14() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf15() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf16() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf17() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf18() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf19() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf20() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf21() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf22() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf23() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf24() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf25() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf26() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf27() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf28() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf29() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf30() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf31() { return hbNotSupported(); }
int CSPHSwdlDeviceInfoClientBase::vf32() { return hbNotSupported(); }
void CSPHSwdlDeviceInfoClientBase::notify1() {}
void CSPHSwdlDeviceInfoClientBase::notify2() {}
