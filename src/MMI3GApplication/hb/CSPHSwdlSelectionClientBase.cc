/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN27CSPHSwdlSelectionClientBaseC2EPv=0x087282a0 _ZN27CSPHSwdlSelectionClientBaseD2Ev=0x0872830c _ZN27CSPHSwdlSelectionClientBaseD1Ev=0x0872838c _ZN27CSPHSwdlSelectionClientBaseD0Ev=0x0872840c _ZThn16_N27CSPHSwdlSelectionClientBaseD1Ev=0x08728380 _ZThn16_N27CSPHSwdlSelectionClientBaseD0Ev=0x08728400 _ZThn16_N27CSPHSwdlSelectionClientBase7notify1Ev=0x087289e4 _ZThn16_N27CSPHSwdlSelectionClientBase7notify2Ev=0x08728a00 _ZTV27CSPHSwdlSelectionClientBase=0x095d92cc _ZN18CHBClient_0872cff8C2Ev=0x0872cff8 _ZN18CHBClient_0872cff8D2Ev=0x0872d01c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHSwdlSelectionClientBase.h"

extern const char sourceFile[] __asm__("s_095d9404");

CSPHSwdlSelectionClientBase::CSPHSwdlSelectionClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHSwdlSelectionClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHSwdlSelectionClientBase::~CSPHSwdlSelectionClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHSwdlSelectionClientBase::request(int id, bool start)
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

int CSPHSwdlSelectionClientBase::vf3() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf4() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf5() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf6() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf7() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf8() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf9() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf10() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf11() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf12() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf13() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf14() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf15() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf16() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf17() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf18() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf19() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf20() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf21() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf22() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf23() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf24() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf25() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf26() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf27() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf28() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf29() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf30() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf31() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf32() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf33() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf34() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf35() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf36() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf37() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf38() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf39() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf40() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf41() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf42() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf43() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf44() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf45() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf46() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf47() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf48() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf49() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf50() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf51() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf52() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf53() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf54() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf55() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf56() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf57() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf58() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf59() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf60() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf61() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf62() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf63() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf64() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf65() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf66() { return hbNotSupported(); }
int CSPHSwdlSelectionClientBase::vf67() { return hbNotSupported(); }
void CSPHSwdlSelectionClientBase::notify1() {}
void CSPHSwdlSelectionClientBase::notify2() {}
