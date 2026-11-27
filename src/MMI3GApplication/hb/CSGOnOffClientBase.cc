/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CSGOnOffClientBaseC2EPv=0x08769b10 _ZN18CSGOnOffClientBaseD2Ev=0x08769b7c _ZN18CSGOnOffClientBaseD1Ev=0x08769bfc _ZN18CSGOnOffClientBaseD0Ev=0x08769c7c _ZThn16_N18CSGOnOffClientBaseD1Ev=0x08769bf0 _ZThn16_N18CSGOnOffClientBaseD0Ev=0x08769c70 _ZThn16_N18CSGOnOffClientBase7notify1Ev=0x0876a0b0 _ZThn16_N18CSGOnOffClientBase7notify2Ev=0x0876a0cc _ZTV18CSGOnOffClientBase=0x095e5528 _ZN18CHBClient_0876c280C2Ev=0x0876c280 _ZN18CHBClient_0876c280D2Ev=0x0876c2a4 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGOnOffClientBase.h"

extern const char sourceFile[] __asm__("s_095e560c");

CSGOnOffClientBase::CSGOnOffClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGOnOffClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGOnOffClientBase::~CSGOnOffClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGOnOffClientBase::request(int id, bool start)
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

int CSGOnOffClientBase::vf3() { return hbNotSupported(); }
int CSGOnOffClientBase::vf4() { return hbNotSupported(); }
int CSGOnOffClientBase::vf5() { return hbNotSupported(); }
int CSGOnOffClientBase::vf6() { return hbNotSupported(); }
int CSGOnOffClientBase::vf7() { return hbNotSupported(); }
int CSGOnOffClientBase::vf8() { return hbNotSupported(); }
int CSGOnOffClientBase::vf9() { return hbNotSupported(); }
int CSGOnOffClientBase::vf10() { return hbNotSupported(); }
int CSGOnOffClientBase::vf11() { return hbNotSupported(); }
int CSGOnOffClientBase::vf12() { return hbNotSupported(); }
int CSGOnOffClientBase::vf13() { return hbNotSupported(); }
int CSGOnOffClientBase::vf14() { return hbNotSupported(); }
int CSGOnOffClientBase::vf15() { return hbNotSupported(); }
int CSGOnOffClientBase::vf16() { return hbNotSupported(); }
int CSGOnOffClientBase::vf17() { return hbNotSupported(); }
int CSGOnOffClientBase::vf18() { return hbNotSupported(); }
int CSGOnOffClientBase::vf19() { return hbNotSupported(); }
int CSGOnOffClientBase::vf20() { return hbNotSupported(); }
int CSGOnOffClientBase::vf21() { return hbNotSupported(); }
int CSGOnOffClientBase::vf22() { return hbNotSupported(); }
int CSGOnOffClientBase::vf23() { return hbNotSupported(); }
int CSGOnOffClientBase::vf24() { return hbNotSupported(); }
int CSGOnOffClientBase::vf25() { return hbNotSupported(); }
int CSGOnOffClientBase::vf26() { return hbNotSupported(); }
int CSGOnOffClientBase::vf27() { return hbNotSupported(); }
int CSGOnOffClientBase::vf28() { return hbNotSupported(); }
int CSGOnOffClientBase::vf29() { return hbNotSupported(); }
int CSGOnOffClientBase::vf30() { return hbNotSupported(); }
int CSGOnOffClientBase::vf31() { return hbNotSupported(); }
int CSGOnOffClientBase::vf32() { return hbNotSupported(); }
int CSGOnOffClientBase::vf33() { return hbNotSupported(); }
int CSGOnOffClientBase::vf34() { return hbNotSupported(); }
int CSGOnOffClientBase::vf35() { return hbNotSupported(); }
int CSGOnOffClientBase::vf36() { return hbNotSupported(); }
int CSGOnOffClientBase::vf37() { return hbNotSupported(); }
int CSGOnOffClientBase::vf38() { return hbNotSupported(); }
int CSGOnOffClientBase::vf39() { return hbNotSupported(); }
int CSGOnOffClientBase::vf40() { return hbNotSupported(); }
int CSGOnOffClientBase::vf41() { return hbNotSupported(); }
int CSGOnOffClientBase::vf42() { return hbNotSupported(); }
int CSGOnOffClientBase::vf43() { return hbNotSupported(); }
int CSGOnOffClientBase::vf44() { return hbNotSupported(); }
int CSGOnOffClientBase::vf45() { return hbNotSupported(); }
int CSGOnOffClientBase::vf46() { return hbNotSupported(); }
void CSGOnOffClientBase::notify1() {}
void CSGOnOffClientBase::notify2() {}
