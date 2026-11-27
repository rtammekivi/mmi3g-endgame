/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN20CSGBrowserClientBaseC2EPv=0x08f67c70 _ZN20CSGBrowserClientBaseD2Ev=0x08f67cdc _ZN20CSGBrowserClientBaseD1Ev=0x08f67d5c _ZN20CSGBrowserClientBaseD0Ev=0x08f67ddc _ZThn16_N20CSGBrowserClientBaseD1Ev=0x08f67d50 _ZThn16_N20CSGBrowserClientBaseD0Ev=0x08f67dd0 _ZThn16_N20CSGBrowserClientBase7notify1Ev=0x08f6833c _ZThn16_N20CSGBrowserClientBase7notify2Ev=0x08f68358 _ZTV20CSGBrowserClientBase=0x09930cbc _ZN18CHBClient_08f6aed4C2Ev=0x08f6aed4 _ZN18CHBClient_08f6aed4D2Ev=0x08f6aef8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGBrowserClientBase.h"

extern const char sourceFile[] __asm__("s_09930ddc");

CSGBrowserClientBase::CSGBrowserClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGBrowserClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGBrowserClientBase::~CSGBrowserClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGBrowserClientBase::request(int id, bool start)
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

int CSGBrowserClientBase::vf3() { return hbNotSupported(); }
int CSGBrowserClientBase::vf4() { return hbNotSupported(); }
int CSGBrowserClientBase::vf5() { return hbNotSupported(); }
int CSGBrowserClientBase::vf6() { return hbNotSupported(); }
int CSGBrowserClientBase::vf7() { return hbNotSupported(); }
int CSGBrowserClientBase::vf8() { return hbNotSupported(); }
int CSGBrowserClientBase::vf9() { return hbNotSupported(); }
int CSGBrowserClientBase::vf10() { return hbNotSupported(); }
int CSGBrowserClientBase::vf11() { return hbNotSupported(); }
int CSGBrowserClientBase::vf12() { return hbNotSupported(); }
int CSGBrowserClientBase::vf13() { return hbNotSupported(); }
int CSGBrowserClientBase::vf14() { return hbNotSupported(); }
int CSGBrowserClientBase::vf15() { return hbNotSupported(); }
int CSGBrowserClientBase::vf16() { return hbNotSupported(); }
int CSGBrowserClientBase::vf17() { return hbNotSupported(); }
int CSGBrowserClientBase::vf18() { return hbNotSupported(); }
int CSGBrowserClientBase::vf19() { return hbNotSupported(); }
int CSGBrowserClientBase::vf20() { return hbNotSupported(); }
int CSGBrowserClientBase::vf21() { return hbNotSupported(); }
int CSGBrowserClientBase::vf22() { return hbNotSupported(); }
int CSGBrowserClientBase::vf23() { return hbNotSupported(); }
int CSGBrowserClientBase::vf24() { return hbNotSupported(); }
int CSGBrowserClientBase::vf25() { return hbNotSupported(); }
int CSGBrowserClientBase::vf26() { return hbNotSupported(); }
int CSGBrowserClientBase::vf27() { return hbNotSupported(); }
int CSGBrowserClientBase::vf28() { return hbNotSupported(); }
int CSGBrowserClientBase::vf29() { return hbNotSupported(); }
int CSGBrowserClientBase::vf30() { return hbNotSupported(); }
int CSGBrowserClientBase::vf31() { return hbNotSupported(); }
int CSGBrowserClientBase::vf32() { return hbNotSupported(); }
int CSGBrowserClientBase::vf33() { return hbNotSupported(); }
int CSGBrowserClientBase::vf34() { return hbNotSupported(); }
int CSGBrowserClientBase::vf35() { return hbNotSupported(); }
int CSGBrowserClientBase::vf36() { return hbNotSupported(); }
int CSGBrowserClientBase::vf37() { return hbNotSupported(); }
int CSGBrowserClientBase::vf38() { return hbNotSupported(); }
int CSGBrowserClientBase::vf39() { return hbNotSupported(); }
int CSGBrowserClientBase::vf40() { return hbNotSupported(); }
int CSGBrowserClientBase::vf41() { return hbNotSupported(); }
int CSGBrowserClientBase::vf42() { return hbNotSupported(); }
int CSGBrowserClientBase::vf43() { return hbNotSupported(); }
int CSGBrowserClientBase::vf44() { return hbNotSupported(); }
int CSGBrowserClientBase::vf45() { return hbNotSupported(); }
int CSGBrowserClientBase::vf46() { return hbNotSupported(); }
int CSGBrowserClientBase::vf47() { return hbNotSupported(); }
int CSGBrowserClientBase::vf48() { return hbNotSupported(); }
int CSGBrowserClientBase::vf49() { return hbNotSupported(); }
int CSGBrowserClientBase::vf50() { return hbNotSupported(); }
int CSGBrowserClientBase::vf51() { return hbNotSupported(); }
int CSGBrowserClientBase::vf52() { return hbNotSupported(); }
int CSGBrowserClientBase::vf53() { return hbNotSupported(); }
int CSGBrowserClientBase::vf54() { return hbNotSupported(); }
int CSGBrowserClientBase::vf55() { return hbNotSupported(); }
int CSGBrowserClientBase::vf56() { return hbNotSupported(); }
int CSGBrowserClientBase::vf57() { return hbNotSupported(); }
int CSGBrowserClientBase::vf58() { return hbNotSupported(); }
int CSGBrowserClientBase::vf59() { return hbNotSupported(); }
int CSGBrowserClientBase::vf60() { return hbNotSupported(); }
int CSGBrowserClientBase::vf61() { return hbNotSupported(); }
void CSGBrowserClientBase::notify1() {}
void CSGBrowserClientBase::notify2() {}
