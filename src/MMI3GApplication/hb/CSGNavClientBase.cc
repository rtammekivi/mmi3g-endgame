/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CSGNavClientBaseC2EPv=0x080fb98c _ZN16CSGNavClientBaseD2Ev=0x080fb9f8 _ZN16CSGNavClientBaseD1Ev=0x080fba78 _ZN16CSGNavClientBaseD0Ev=0x080fbaf8 _ZThn16_N16CSGNavClientBaseD1Ev=0x080fba6c _ZThn16_N16CSGNavClientBaseD0Ev=0x080fbaec _ZThn16_N16CSGNavClientBase7notify1Ev=0x080fc904 _ZThn16_N16CSGNavClientBase7notify2Ev=0x080fc920 _ZTV16CSGNavClientBase=0x093e8270 _ZN18CHBClient_08108aecC2Ev=0x08108aec _ZN18CHBClient_08108aecD2Ev=0x08108b10 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGNavClientBase.h"

extern const char sourceFile[] __asm__("s_093e854c");

CSGNavClientBase::CSGNavClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGNavClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGNavClientBase::~CSGNavClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGNavClientBase::request(int id, bool start)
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

int CSGNavClientBase::vf3() { return hbNotSupported(); }
int CSGNavClientBase::vf4() { return hbNotSupported(); }
int CSGNavClientBase::vf5() { return hbNotSupported(); }
int CSGNavClientBase::vf6() { return hbNotSupported(); }
int CSGNavClientBase::vf7() { return hbNotSupported(); }
int CSGNavClientBase::vf8() { return hbNotSupported(); }
int CSGNavClientBase::vf9() { return hbNotSupported(); }
int CSGNavClientBase::vf10() { return hbNotSupported(); }
int CSGNavClientBase::vf11() { return hbNotSupported(); }
int CSGNavClientBase::vf12() { return hbNotSupported(); }
int CSGNavClientBase::vf13() { return hbNotSupported(); }
int CSGNavClientBase::vf14() { return hbNotSupported(); }
int CSGNavClientBase::vf15() { return hbNotSupported(); }
int CSGNavClientBase::vf16() { return hbNotSupported(); }
int CSGNavClientBase::vf17() { return hbNotSupported(); }
int CSGNavClientBase::vf18() { return hbNotSupported(); }
int CSGNavClientBase::vf19() { return hbNotSupported(); }
int CSGNavClientBase::vf20() { return hbNotSupported(); }
int CSGNavClientBase::vf21() { return hbNotSupported(); }
int CSGNavClientBase::vf22() { return hbNotSupported(); }
int CSGNavClientBase::vf23() { return hbNotSupported(); }
int CSGNavClientBase::vf24() { return hbNotSupported(); }
int CSGNavClientBase::vf25() { return hbNotSupported(); }
int CSGNavClientBase::vf26() { return hbNotSupported(); }
int CSGNavClientBase::vf27() { return hbNotSupported(); }
int CSGNavClientBase::vf28() { return hbNotSupported(); }
int CSGNavClientBase::vf29() { return hbNotSupported(); }
int CSGNavClientBase::vf30() { return hbNotSupported(); }
int CSGNavClientBase::vf31() { return hbNotSupported(); }
int CSGNavClientBase::vf32() { return hbNotSupported(); }
int CSGNavClientBase::vf33() { return hbNotSupported(); }
int CSGNavClientBase::vf34() { return hbNotSupported(); }
int CSGNavClientBase::vf35() { return hbNotSupported(); }
int CSGNavClientBase::vf36() { return hbNotSupported(); }
int CSGNavClientBase::vf37() { return hbNotSupported(); }
int CSGNavClientBase::vf38() { return hbNotSupported(); }
int CSGNavClientBase::vf39() { return hbNotSupported(); }
int CSGNavClientBase::vf40() { return hbNotSupported(); }
int CSGNavClientBase::vf41() { return hbNotSupported(); }
int CSGNavClientBase::vf42() { return hbNotSupported(); }
int CSGNavClientBase::vf43() { return hbNotSupported(); }
int CSGNavClientBase::vf44() { return hbNotSupported(); }
int CSGNavClientBase::vf45() { return hbNotSupported(); }
int CSGNavClientBase::vf46() { return hbNotSupported(); }
int CSGNavClientBase::vf47() { return hbNotSupported(); }
int CSGNavClientBase::vf48() { return hbNotSupported(); }
int CSGNavClientBase::vf49() { return hbNotSupported(); }
int CSGNavClientBase::vf50() { return hbNotSupported(); }
int CSGNavClientBase::vf51() { return hbNotSupported(); }
int CSGNavClientBase::vf52() { return hbNotSupported(); }
int CSGNavClientBase::vf53() { return hbNotSupported(); }
int CSGNavClientBase::vf54() { return hbNotSupported(); }
int CSGNavClientBase::vf55() { return hbNotSupported(); }
int CSGNavClientBase::vf56() { return hbNotSupported(); }
int CSGNavClientBase::vf57() { return hbNotSupported(); }
int CSGNavClientBase::vf58() { return hbNotSupported(); }
int CSGNavClientBase::vf59() { return hbNotSupported(); }
int CSGNavClientBase::vf60() { return hbNotSupported(); }
int CSGNavClientBase::vf61() { return hbNotSupported(); }
int CSGNavClientBase::vf62() { return hbNotSupported(); }
int CSGNavClientBase::vf63() { return hbNotSupported(); }
int CSGNavClientBase::vf64() { return hbNotSupported(); }
int CSGNavClientBase::vf65() { return hbNotSupported(); }
int CSGNavClientBase::vf66() { return hbNotSupported(); }
int CSGNavClientBase::vf67() { return hbNotSupported(); }
int CSGNavClientBase::vf68() { return hbNotSupported(); }
int CSGNavClientBase::vf69() { return hbNotSupported(); }
int CSGNavClientBase::vf70() { return hbNotSupported(); }
int CSGNavClientBase::vf71() { return hbNotSupported(); }
int CSGNavClientBase::vf72() { return hbNotSupported(); }
int CSGNavClientBase::vf73() { return hbNotSupported(); }
int CSGNavClientBase::vf74() { return hbNotSupported(); }
int CSGNavClientBase::vf75() { return hbNotSupported(); }
int CSGNavClientBase::vf76() { return hbNotSupported(); }
int CSGNavClientBase::vf77() { return hbNotSupported(); }
int CSGNavClientBase::vf78() { return hbNotSupported(); }
int CSGNavClientBase::vf79() { return hbNotSupported(); }
int CSGNavClientBase::vf80() { return hbNotSupported(); }
int CSGNavClientBase::vf81() { return hbNotSupported(); }
int CSGNavClientBase::vf82() { return hbNotSupported(); }
int CSGNavClientBase::vf83() { return hbNotSupported(); }
int CSGNavClientBase::vf84() { return hbNotSupported(); }
int CSGNavClientBase::vf85() { return hbNotSupported(); }
int CSGNavClientBase::vf86() { return hbNotSupported(); }
int CSGNavClientBase::vf87() { return hbNotSupported(); }
int CSGNavClientBase::vf88() { return hbNotSupported(); }
int CSGNavClientBase::vf89() { return hbNotSupported(); }
int CSGNavClientBase::vf90() { return hbNotSupported(); }
int CSGNavClientBase::vf91() { return hbNotSupported(); }
int CSGNavClientBase::vf92() { return hbNotSupported(); }
int CSGNavClientBase::vf93() { return hbNotSupported(); }
int CSGNavClientBase::vf94() { return hbNotSupported(); }
int CSGNavClientBase::vf95() { return hbNotSupported(); }
int CSGNavClientBase::vf96() { return hbNotSupported(); }
int CSGNavClientBase::vf97() { return hbNotSupported(); }
int CSGNavClientBase::vf98() { return hbNotSupported(); }
int CSGNavClientBase::vf99() { return hbNotSupported(); }
int CSGNavClientBase::vf100() { return hbNotSupported(); }
int CSGNavClientBase::vf101() { return hbNotSupported(); }
int CSGNavClientBase::vf102() { return hbNotSupported(); }
int CSGNavClientBase::vf103() { return hbNotSupported(); }
int CSGNavClientBase::vf104() { return hbNotSupported(); }
int CSGNavClientBase::vf105() { return hbNotSupported(); }
int CSGNavClientBase::vf106() { return hbNotSupported(); }
int CSGNavClientBase::vf107() { return hbNotSupported(); }
int CSGNavClientBase::vf108() { return hbNotSupported(); }
int CSGNavClientBase::vf109() { return hbNotSupported(); }
int CSGNavClientBase::vf110() { return hbNotSupported(); }
int CSGNavClientBase::vf111() { return hbNotSupported(); }
int CSGNavClientBase::vf112() { return hbNotSupported(); }
int CSGNavClientBase::vf113() { return hbNotSupported(); }
int CSGNavClientBase::vf114() { return hbNotSupported(); }
int CSGNavClientBase::vf115() { return hbNotSupported(); }
int CSGNavClientBase::vf116() { return hbNotSupported(); }
int CSGNavClientBase::vf117() { return hbNotSupported(); }
int CSGNavClientBase::vf118() { return hbNotSupported(); }
int CSGNavClientBase::vf119() { return hbNotSupported(); }
int CSGNavClientBase::vf120() { return hbNotSupported(); }
int CSGNavClientBase::vf121() { return hbNotSupported(); }
int CSGNavClientBase::vf122() { return hbNotSupported(); }
int CSGNavClientBase::vf123() { return hbNotSupported(); }
int CSGNavClientBase::vf124() { return hbNotSupported(); }
int CSGNavClientBase::vf125() { return hbNotSupported(); }
int CSGNavClientBase::vf126() { return hbNotSupported(); }
int CSGNavClientBase::vf127() { return hbNotSupported(); }
int CSGNavClientBase::vf128() { return hbNotSupported(); }
int CSGNavClientBase::vf129() { return hbNotSupported(); }
int CSGNavClientBase::vf130() { return hbNotSupported(); }
int CSGNavClientBase::vf131() { return hbNotSupported(); }
int CSGNavClientBase::vf132() { return hbNotSupported(); }
int CSGNavClientBase::vf133() { return hbNotSupported(); }
int CSGNavClientBase::vf134() { return hbNotSupported(); }
int CSGNavClientBase::vf135() { return hbNotSupported(); }
int CSGNavClientBase::vf136() { return hbNotSupported(); }
int CSGNavClientBase::vf137() { return hbNotSupported(); }
int CSGNavClientBase::vf138() { return hbNotSupported(); }
int CSGNavClientBase::vf139() { return hbNotSupported(); }
int CSGNavClientBase::vf140() { return hbNotSupported(); }
int CSGNavClientBase::vf141() { return hbNotSupported(); }
int CSGNavClientBase::vf142() { return hbNotSupported(); }
int CSGNavClientBase::vf143() { return hbNotSupported(); }
int CSGNavClientBase::vf144() { return hbNotSupported(); }
int CSGNavClientBase::vf145() { return hbNotSupported(); }
int CSGNavClientBase::vf146() { return hbNotSupported(); }
int CSGNavClientBase::vf147() { return hbNotSupported(); }
int CSGNavClientBase::vf148() { return hbNotSupported(); }
int CSGNavClientBase::vf149() { return hbNotSupported(); }
int CSGNavClientBase::vf150() { return hbNotSupported(); }
int CSGNavClientBase::vf151() { return hbNotSupported(); }
int CSGNavClientBase::vf152() { return hbNotSupported(); }
int CSGNavClientBase::vf153() { return hbNotSupported(); }
int CSGNavClientBase::vf154() { return hbNotSupported(); }
int CSGNavClientBase::vf155() { return hbNotSupported(); }
int CSGNavClientBase::vf156() { return hbNotSupported(); }
int CSGNavClientBase::vf157() { return hbNotSupported(); }
int CSGNavClientBase::vf158() { return hbNotSupported(); }
int CSGNavClientBase::vf159() { return hbNotSupported(); }
int CSGNavClientBase::vf160() { return hbNotSupported(); }
int CSGNavClientBase::vf161() { return hbNotSupported(); }
int CSGNavClientBase::vf162() { return hbNotSupported(); }
int CSGNavClientBase::vf163() { return hbNotSupported(); }
int CSGNavClientBase::vf164() { return hbNotSupported(); }
int CSGNavClientBase::vf165() { return hbNotSupported(); }
int CSGNavClientBase::vf166() { return hbNotSupported(); }
int CSGNavClientBase::vf167() { return hbNotSupported(); }
int CSGNavClientBase::vf168() { return hbNotSupported(); }
int CSGNavClientBase::vf169() { return hbNotSupported(); }
int CSGNavClientBase::vf170() { return hbNotSupported(); }
int CSGNavClientBase::vf171() { return hbNotSupported(); }
int CSGNavClientBase::vf172() { return hbNotSupported(); }
void CSGNavClientBase::notify1() {}
void CSGNavClientBase::notify2() {}
