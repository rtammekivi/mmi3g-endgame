/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSPSwdlDevCtrlClientBaseC2EPv=0x086c070c _ZN24CSPSwdlDevCtrlClientBaseD2Ev=0x086c0778 _ZN24CSPSwdlDevCtrlClientBaseD1Ev=0x086c07f8 _ZN24CSPSwdlDevCtrlClientBaseD0Ev=0x086c0878 _ZThn16_N24CSPSwdlDevCtrlClientBaseD1Ev=0x086c07ec _ZThn16_N24CSPSwdlDevCtrlClientBaseD0Ev=0x086c086c _ZThn16_N24CSPSwdlDevCtrlClientBase7notify1Ev=0x086c0cd4 _ZThn16_N24CSPSwdlDevCtrlClientBase7notify2Ev=0x086c0cf0 _ZTV24CSPSwdlDevCtrlClientBase=0x095c6ae4 _ZN18CHBClient_086c3d20C2Ev=0x086c3d20 _ZN18CHBClient_086c3d20D2Ev=0x086c3d44 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSwdlDevCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_095c6bd0");

CSPSwdlDevCtrlClientBase::CSPSwdlDevCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPSwdlDevCtrlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSwdlDevCtrlClientBase::~CSPSwdlDevCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPSwdlDevCtrlClientBase::request(int id, bool start)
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

int CSPSwdlDevCtrlClientBase::vf3() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf4() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf5() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf6() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf7() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf8() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf9() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf10() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf11() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf12() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf13() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf14() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf15() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf16() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf17() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf18() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf19() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf20() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf21() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf22() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf23() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf24() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf25() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf26() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf27() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf28() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf29() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf30() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf31() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf32() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf33() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf34() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf35() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf36() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf37() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf38() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf39() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf40() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf41() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf42() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf43() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf44() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf45() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf46() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf47() { return hbNotSupported(); }
int CSPSwdlDevCtrlClientBase::vf48() { return hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::notify1() {}
void CSPSwdlDevCtrlClientBase::notify2() {}
