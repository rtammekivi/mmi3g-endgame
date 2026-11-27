/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPHTelephonyClientBaseC2EPv=0x087307e0 _ZN23CSPHTelephonyClientBaseD2Ev=0x0873084c _ZN23CSPHTelephonyClientBaseD1Ev=0x087308cc _ZN23CSPHTelephonyClientBaseD0Ev=0x0873094c _ZThn16_N23CSPHTelephonyClientBaseD1Ev=0x087308c0 _ZThn16_N23CSPHTelephonyClientBaseD0Ev=0x08730940 _ZThn16_N23CSPHTelephonyClientBase7notify1Ev=0x08730f60 _ZThn16_N23CSPHTelephonyClientBase7notify2Ev=0x08730f7c _ZTV23CSPHTelephonyClientBase=0x095d99cc _ZN18CHBClient_08733d9cC2Ev=0x08733d9c _ZN18CHBClient_08733d9cD2Ev=0x08733dc0 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHTelephonyClientBase.h"

extern const char sourceFile[] __asm__("s_095d9b10");

CSPHTelephonyClientBase::CSPHTelephonyClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHTelephonyClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHTelephonyClientBase::~CSPHTelephonyClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHTelephonyClientBase::request(int id, bool start)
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

int CSPHTelephonyClientBase::vf3() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf4() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf5() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf6() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf7() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf8() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf9() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf10() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf11() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf12() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf13() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf14() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf15() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf16() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf17() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf18() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf19() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf20() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf21() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf22() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf23() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf24() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf25() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf26() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf27() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf28() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf29() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf30() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf31() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf32() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf33() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf34() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf35() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf36() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf37() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf38() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf39() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf40() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf41() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf42() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf43() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf44() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf45() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf46() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf47() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf48() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf49() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf50() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf51() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf52() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf53() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf54() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf55() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf56() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf57() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf58() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf59() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf60() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf61() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf62() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf63() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf64() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf65() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf66() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf67() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf68() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf69() { return hbNotSupported(); }
int CSPHTelephonyClientBase::vf70() { return hbNotSupported(); }
void CSPHTelephonyClientBase::notify1() {}
void CSPHTelephonyClientBase::notify2() {}
