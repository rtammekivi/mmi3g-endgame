/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN31CSGRouteTreeExtensionClientBaseC2EPv=0x08dd1fe4 _ZN31CSGRouteTreeExtensionClientBaseD2Ev=0x08dd2050 _ZN31CSGRouteTreeExtensionClientBaseD1Ev=0x08dd20d0 _ZN31CSGRouteTreeExtensionClientBaseD0Ev=0x08dd2150 _ZThn16_N31CSGRouteTreeExtensionClientBaseD1Ev=0x08dd20c4 _ZThn16_N31CSGRouteTreeExtensionClientBaseD0Ev=0x08dd2144 _ZThn16_N31CSGRouteTreeExtensionClientBase7notify1Ev=0x08dd241c _ZThn16_N31CSGRouteTreeExtensionClientBase7notify2Ev=0x08dd2438 _ZTV31CSGRouteTreeExtensionClientBase=0x09852100 _ZN18CHBClient_08dd320cC2Ev=0x08dd320c _ZN18CHBClient_08dd320cD2Ev=0x08dd3230 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGRouteTreeExtensionClientBase.h"

extern const char sourceFile[] __asm__("s_0985219c");

CSGRouteTreeExtensionClientBase::CSGRouteTreeExtensionClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGRouteTreeExtensionClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGRouteTreeExtensionClientBase::~CSGRouteTreeExtensionClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGRouteTreeExtensionClientBase::request(int id, bool start)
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

int CSGRouteTreeExtensionClientBase::vf3() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf4() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf5() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf6() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf7() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf8() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf9() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf10() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf11() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf12() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf13() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf14() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf15() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf16() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf17() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf18() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf19() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf20() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf21() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf22() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf23() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf24() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf25() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf26() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf27() { return hbNotSupported(); }
int CSGRouteTreeExtensionClientBase::vf28() { return hbNotSupported(); }
void CSGRouteTreeExtensionClientBase::notify1() {}
void CSGRouteTreeExtensionClientBase::notify2() {}
