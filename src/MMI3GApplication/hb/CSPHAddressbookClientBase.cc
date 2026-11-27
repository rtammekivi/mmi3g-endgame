/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CSPHAddressbookClientBaseC2EPv=0x09122888 _ZN25CSPHAddressbookClientBaseD2Ev=0x091228f4 _ZN25CSPHAddressbookClientBaseD1Ev=0x09122974 _ZN25CSPHAddressbookClientBaseD0Ev=0x091229f4 _ZThn16_N25CSPHAddressbookClientBaseD1Ev=0x09122968 _ZThn16_N25CSPHAddressbookClientBaseD0Ev=0x091229e8 _ZThn16_N25CSPHAddressbookClientBase7notify1Ev=0x09122f40 _ZThn16_N25CSPHAddressbookClientBase7notify2Ev=0x09122f5c _ZTV25CSPHAddressbookClientBase=0x099d18ac _ZN18CHBClient_09126d78C2Ev=0x09126d78 _ZN18CHBClient_09126d78D2Ev=0x09126d9c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHAddressbookClientBase.h"

extern const char sourceFile[] __asm__("s_099d19c8");

CSPHAddressbookClientBase::CSPHAddressbookClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHAddressbookClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHAddressbookClientBase::~CSPHAddressbookClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHAddressbookClientBase::request(int id, bool start)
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

int CSPHAddressbookClientBase::vf3() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf4() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf5() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf6() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf7() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf8() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf9() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf10() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf11() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf12() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf13() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf14() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf15() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf16() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf17() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf18() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf19() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf20() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf21() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf22() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf23() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf24() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf25() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf26() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf27() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf28() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf29() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf30() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf31() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf32() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf33() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf34() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf35() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf36() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf37() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf38() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf39() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf40() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf41() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf42() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf43() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf44() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf45() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf46() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf47() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf48() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf49() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf50() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf51() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf52() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf53() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf54() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf55() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf56() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf57() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf58() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf59() { return hbNotSupported(); }
int CSPHAddressbookClientBase::vf60() { return hbNotSupported(); }
void CSPHAddressbookClientBase::notify1() {}
void CSPHAddressbookClientBase::notify2() {}
