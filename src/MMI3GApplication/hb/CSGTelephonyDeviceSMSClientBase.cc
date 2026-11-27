/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN31CSGTelephonyDeviceSMSClientBaseC2EPv=0x08fdf290 _ZN31CSGTelephonyDeviceSMSClientBaseD2Ev=0x08fdf2fc _ZN31CSGTelephonyDeviceSMSClientBaseD1Ev=0x08fdf37c _ZN31CSGTelephonyDeviceSMSClientBaseD0Ev=0x08fdf3fc _ZThn16_N31CSGTelephonyDeviceSMSClientBaseD1Ev=0x08fdf370 _ZThn16_N31CSGTelephonyDeviceSMSClientBaseD0Ev=0x08fdf3f0 _ZThn16_N31CSGTelephonyDeviceSMSClientBase7notify1Ev=0x08fdf754 _ZThn16_N31CSGTelephonyDeviceSMSClientBase7notify2Ev=0x08fdf770 _ZTV31CSGTelephonyDeviceSMSClientBase=0x09970260 _ZN18CHBClient_08fe0a38C2Ev=0x08fe0a38 _ZN18CHBClient_08fe0a38D2Ev=0x08fe0a5c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTelephonyDeviceSMSClientBase.h"

extern const char sourceFile[] __asm__("s_09970318");

CSGTelephonyDeviceSMSClientBase::CSGTelephonyDeviceSMSClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTelephonyDeviceSMSClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTelephonyDeviceSMSClientBase::~CSGTelephonyDeviceSMSClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGTelephonyDeviceSMSClientBase::request(int id, bool start)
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

int CSGTelephonyDeviceSMSClientBase::vf3() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf4() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf5() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf6() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf7() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf8() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf9() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf10() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf11() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf12() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf13() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf14() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf15() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf16() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf17() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf18() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf19() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf20() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf21() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf22() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf23() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf24() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf25() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf26() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf27() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf28() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf29() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf30() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf31() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf32() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf33() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf34() { return hbNotSupported(); }
int CSGTelephonyDeviceSMSClientBase::vf35() { return hbNotSupported(); }
void CSGTelephonyDeviceSMSClientBase::notify1() {}
void CSGTelephonyDeviceSMSClientBase::notify2() {}
