/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN19CSGMapAppClientBaseC2EPv=0x08dc9234 _ZN19CSGMapAppClientBaseD2Ev=0x08dc92a0 _ZN19CSGMapAppClientBaseD1Ev=0x08dc9320 _ZN19CSGMapAppClientBaseD0Ev=0x08dc93a0 _ZThn16_N19CSGMapAppClientBaseD1Ev=0x08dc9314 _ZThn16_N19CSGMapAppClientBaseD0Ev=0x08dc9394 _ZThn16_N19CSGMapAppClientBase7notify1Ev=0x08dc9ce8 _ZThn16_N19CSGMapAppClientBase7notify2Ev=0x08dc9d04 _ZTV19CSGMapAppClientBase=0x09851738 _ZN18CHBClient_08dcc350C2Ev=0x08dcc350 _ZN18CHBClient_08dcc350D2Ev=0x08dcc374 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGMapAppClientBase.h"

extern const char sourceFile[] __asm__("s_09851920");

CSGMapAppClientBase::CSGMapAppClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGMapAppClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGMapAppClientBase::~CSGMapAppClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGMapAppClientBase::request(int id, bool start)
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

int CSGMapAppClientBase::vf3() { return hbNotSupported(); }
int CSGMapAppClientBase::vf4() { return hbNotSupported(); }
int CSGMapAppClientBase::vf5() { return hbNotSupported(); }
int CSGMapAppClientBase::vf6() { return hbNotSupported(); }
int CSGMapAppClientBase::vf7() { return hbNotSupported(); }
int CSGMapAppClientBase::vf8() { return hbNotSupported(); }
int CSGMapAppClientBase::vf9() { return hbNotSupported(); }
int CSGMapAppClientBase::vf10() { return hbNotSupported(); }
int CSGMapAppClientBase::vf11() { return hbNotSupported(); }
int CSGMapAppClientBase::vf12() { return hbNotSupported(); }
int CSGMapAppClientBase::vf13() { return hbNotSupported(); }
int CSGMapAppClientBase::vf14() { return hbNotSupported(); }
int CSGMapAppClientBase::vf15() { return hbNotSupported(); }
int CSGMapAppClientBase::vf16() { return hbNotSupported(); }
int CSGMapAppClientBase::vf17() { return hbNotSupported(); }
int CSGMapAppClientBase::vf18() { return hbNotSupported(); }
int CSGMapAppClientBase::vf19() { return hbNotSupported(); }
int CSGMapAppClientBase::vf20() { return hbNotSupported(); }
int CSGMapAppClientBase::vf21() { return hbNotSupported(); }
int CSGMapAppClientBase::vf22() { return hbNotSupported(); }
int CSGMapAppClientBase::vf23() { return hbNotSupported(); }
int CSGMapAppClientBase::vf24() { return hbNotSupported(); }
int CSGMapAppClientBase::vf25() { return hbNotSupported(); }
int CSGMapAppClientBase::vf26() { return hbNotSupported(); }
int CSGMapAppClientBase::vf27() { return hbNotSupported(); }
int CSGMapAppClientBase::vf28() { return hbNotSupported(); }
int CSGMapAppClientBase::vf29() { return hbNotSupported(); }
int CSGMapAppClientBase::vf30() { return hbNotSupported(); }
int CSGMapAppClientBase::vf31() { return hbNotSupported(); }
int CSGMapAppClientBase::vf32() { return hbNotSupported(); }
int CSGMapAppClientBase::vf33() { return hbNotSupported(); }
int CSGMapAppClientBase::vf34() { return hbNotSupported(); }
int CSGMapAppClientBase::vf35() { return hbNotSupported(); }
int CSGMapAppClientBase::vf36() { return hbNotSupported(); }
int CSGMapAppClientBase::vf37() { return hbNotSupported(); }
int CSGMapAppClientBase::vf38() { return hbNotSupported(); }
int CSGMapAppClientBase::vf39() { return hbNotSupported(); }
int CSGMapAppClientBase::vf40() { return hbNotSupported(); }
int CSGMapAppClientBase::vf41() { return hbNotSupported(); }
int CSGMapAppClientBase::vf42() { return hbNotSupported(); }
int CSGMapAppClientBase::vf43() { return hbNotSupported(); }
int CSGMapAppClientBase::vf44() { return hbNotSupported(); }
int CSGMapAppClientBase::vf45() { return hbNotSupported(); }
int CSGMapAppClientBase::vf46() { return hbNotSupported(); }
int CSGMapAppClientBase::vf47() { return hbNotSupported(); }
int CSGMapAppClientBase::vf48() { return hbNotSupported(); }
int CSGMapAppClientBase::vf49() { return hbNotSupported(); }
int CSGMapAppClientBase::vf50() { return hbNotSupported(); }
int CSGMapAppClientBase::vf51() { return hbNotSupported(); }
int CSGMapAppClientBase::vf52() { return hbNotSupported(); }
int CSGMapAppClientBase::vf53() { return hbNotSupported(); }
int CSGMapAppClientBase::vf54() { return hbNotSupported(); }
int CSGMapAppClientBase::vf55() { return hbNotSupported(); }
int CSGMapAppClientBase::vf56() { return hbNotSupported(); }
int CSGMapAppClientBase::vf57() { return hbNotSupported(); }
int CSGMapAppClientBase::vf58() { return hbNotSupported(); }
int CSGMapAppClientBase::vf59() { return hbNotSupported(); }
int CSGMapAppClientBase::vf60() { return hbNotSupported(); }
int CSGMapAppClientBase::vf61() { return hbNotSupported(); }
int CSGMapAppClientBase::vf62() { return hbNotSupported(); }
int CSGMapAppClientBase::vf63() { return hbNotSupported(); }
int CSGMapAppClientBase::vf64() { return hbNotSupported(); }
int CSGMapAppClientBase::vf65() { return hbNotSupported(); }
int CSGMapAppClientBase::vf66() { return hbNotSupported(); }
int CSGMapAppClientBase::vf67() { return hbNotSupported(); }
int CSGMapAppClientBase::vf68() { return hbNotSupported(); }
int CSGMapAppClientBase::vf69() { return hbNotSupported(); }
int CSGMapAppClientBase::vf70() { return hbNotSupported(); }
int CSGMapAppClientBase::vf71() { return hbNotSupported(); }
int CSGMapAppClientBase::vf72() { return hbNotSupported(); }
int CSGMapAppClientBase::vf73() { return hbNotSupported(); }
int CSGMapAppClientBase::vf74() { return hbNotSupported(); }
int CSGMapAppClientBase::vf75() { return hbNotSupported(); }
int CSGMapAppClientBase::vf76() { return hbNotSupported(); }
int CSGMapAppClientBase::vf77() { return hbNotSupported(); }
int CSGMapAppClientBase::vf78() { return hbNotSupported(); }
int CSGMapAppClientBase::vf79() { return hbNotSupported(); }
int CSGMapAppClientBase::vf80() { return hbNotSupported(); }
int CSGMapAppClientBase::vf81() { return hbNotSupported(); }
int CSGMapAppClientBase::vf82() { return hbNotSupported(); }
int CSGMapAppClientBase::vf83() { return hbNotSupported(); }
int CSGMapAppClientBase::vf84() { return hbNotSupported(); }
int CSGMapAppClientBase::vf85() { return hbNotSupported(); }
int CSGMapAppClientBase::vf86() { return hbNotSupported(); }
int CSGMapAppClientBase::vf87() { return hbNotSupported(); }
int CSGMapAppClientBase::vf88() { return hbNotSupported(); }
int CSGMapAppClientBase::vf89() { return hbNotSupported(); }
int CSGMapAppClientBase::vf90() { return hbNotSupported(); }
int CSGMapAppClientBase::vf91() { return hbNotSupported(); }
int CSGMapAppClientBase::vf92() { return hbNotSupported(); }
int CSGMapAppClientBase::vf93() { return hbNotSupported(); }
int CSGMapAppClientBase::vf94() { return hbNotSupported(); }
int CSGMapAppClientBase::vf95() { return hbNotSupported(); }
int CSGMapAppClientBase::vf96() { return hbNotSupported(); }
int CSGMapAppClientBase::vf97() { return hbNotSupported(); }
int CSGMapAppClientBase::vf98() { return hbNotSupported(); }
int CSGMapAppClientBase::vf99() { return hbNotSupported(); }
int CSGMapAppClientBase::vf100() { return hbNotSupported(); }
int CSGMapAppClientBase::vf101() { return hbNotSupported(); }
int CSGMapAppClientBase::vf102() { return hbNotSupported(); }
int CSGMapAppClientBase::vf103() { return hbNotSupported(); }
int CSGMapAppClientBase::vf104() { return hbNotSupported(); }
int CSGMapAppClientBase::vf105() { return hbNotSupported(); }
int CSGMapAppClientBase::vf106() { return hbNotSupported(); }
int CSGMapAppClientBase::vf107() { return hbNotSupported(); }
int CSGMapAppClientBase::vf108() { return hbNotSupported(); }
int CSGMapAppClientBase::vf109() { return hbNotSupported(); }
int CSGMapAppClientBase::vf110() { return hbNotSupported(); }
int CSGMapAppClientBase::vf111() { return hbNotSupported(); }
void CSGMapAppClientBase::notify1() {}
void CSGMapAppClientBase::notify2() {}
