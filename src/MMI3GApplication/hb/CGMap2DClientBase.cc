/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CGMap2DClientBaseC2EPv=0x0936f760 _ZN17CGMap2DClientBaseD2Ev=0x0936f7cc _ZN17CGMap2DClientBaseD1Ev=0x0936f84c _ZN17CGMap2DClientBaseD0Ev=0x0936f8cc _ZThn16_N17CGMap2DClientBaseD1Ev=0x0936f840 _ZThn16_N17CGMap2DClientBaseD0Ev=0x0936f8c0 _ZThn16_N17CGMap2DClientBase7notify1Ev=0x09370140 _ZThn16_N17CGMap2DClientBase7notify2Ev=0x0937015c _ZTV17CGMap2DClientBase=0x09a187c8 _ZN18CHBClient_08d2d144C2Ev=0x08d2d144 _ZN18CHBClient_08d2d144D2Ev=0x08d2d168 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CGMap2DClientBase.h"

extern const char sourceFile[] __asm__("s_09a18994");

CGMap2DClientBase::CGMap2DClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CGMap2DClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CGMap2DClientBase::~CGMap2DClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CGMap2DClientBase::vf3() { return hbNotSupported(); }
int CGMap2DClientBase::vf4() { return hbNotSupported(); }
int CGMap2DClientBase::vf5() { return hbNotSupported(); }
int CGMap2DClientBase::vf6() { return hbNotSupported(); }
int CGMap2DClientBase::vf7() { return hbNotSupported(); }
int CGMap2DClientBase::vf8() { return hbNotSupported(); }
int CGMap2DClientBase::vf9() { return hbNotSupported(); }
int CGMap2DClientBase::vf10() { return hbNotSupported(); }
int CGMap2DClientBase::vf11() { return hbNotSupported(); }
int CGMap2DClientBase::vf12() { return hbNotSupported(); }
int CGMap2DClientBase::vf13() { return hbNotSupported(); }
int CGMap2DClientBase::vf14() { return hbNotSupported(); }
int CGMap2DClientBase::vf15() { return hbNotSupported(); }
int CGMap2DClientBase::vf16() { return hbNotSupported(); }
int CGMap2DClientBase::vf17() { return hbNotSupported(); }
int CGMap2DClientBase::vf18() { return hbNotSupported(); }
int CGMap2DClientBase::vf19() { return hbNotSupported(); }
int CGMap2DClientBase::vf20() { return hbNotSupported(); }
int CGMap2DClientBase::vf21() { return hbNotSupported(); }
int CGMap2DClientBase::vf22() { return hbNotSupported(); }
int CGMap2DClientBase::vf23() { return hbNotSupported(); }
int CGMap2DClientBase::vf24() { return hbNotSupported(); }
int CGMap2DClientBase::vf25() { return hbNotSupported(); }
int CGMap2DClientBase::vf26() { return hbNotSupported(); }
int CGMap2DClientBase::vf27() { return hbNotSupported(); }
int CGMap2DClientBase::vf28() { return hbNotSupported(); }
int CGMap2DClientBase::vf29() { return hbNotSupported(); }
int CGMap2DClientBase::vf30() { return hbNotSupported(); }
int CGMap2DClientBase::vf31() { return hbNotSupported(); }
int CGMap2DClientBase::vf32() { return hbNotSupported(); }
int CGMap2DClientBase::vf33() { return hbNotSupported(); }
int CGMap2DClientBase::vf34() { return hbNotSupported(); }
int CGMap2DClientBase::vf35() { return hbNotSupported(); }
int CGMap2DClientBase::vf36() { return hbNotSupported(); }
int CGMap2DClientBase::vf37() { return hbNotSupported(); }
int CGMap2DClientBase::vf38() { return hbNotSupported(); }
int CGMap2DClientBase::vf39() { return hbNotSupported(); }
int CGMap2DClientBase::vf40() { return hbNotSupported(); }
int CGMap2DClientBase::vf41() { return hbNotSupported(); }
int CGMap2DClientBase::vf42() { return hbNotSupported(); }
int CGMap2DClientBase::vf43() { return hbNotSupported(); }
int CGMap2DClientBase::vf44() { return hbNotSupported(); }
int CGMap2DClientBase::vf45() { return hbNotSupported(); }
int CGMap2DClientBase::vf46() { return hbNotSupported(); }
int CGMap2DClientBase::vf47() { return hbNotSupported(); }
int CGMap2DClientBase::vf48() { return hbNotSupported(); }
int CGMap2DClientBase::vf49() { return hbNotSupported(); }
int CGMap2DClientBase::vf50() { return hbNotSupported(); }
int CGMap2DClientBase::vf51() { return hbNotSupported(); }
int CGMap2DClientBase::vf52() { return hbNotSupported(); }
int CGMap2DClientBase::vf53() { return hbNotSupported(); }
int CGMap2DClientBase::vf54() { return hbNotSupported(); }
int CGMap2DClientBase::vf55() { return hbNotSupported(); }
int CGMap2DClientBase::vf56() { return hbNotSupported(); }
int CGMap2DClientBase::vf57() { return hbNotSupported(); }
int CGMap2DClientBase::vf58() { return hbNotSupported(); }
int CGMap2DClientBase::vf59() { return hbNotSupported(); }
int CGMap2DClientBase::vf60() { return hbNotSupported(); }
int CGMap2DClientBase::vf61() { return hbNotSupported(); }
int CGMap2DClientBase::vf62() { return hbNotSupported(); }
int CGMap2DClientBase::vf63() { return hbNotSupported(); }
int CGMap2DClientBase::vf64() { return hbNotSupported(); }
int CGMap2DClientBase::vf65() { return hbNotSupported(); }
int CGMap2DClientBase::vf66() { return hbNotSupported(); }
int CGMap2DClientBase::vf67() { return hbNotSupported(); }
int CGMap2DClientBase::vf68() { return hbNotSupported(); }
int CGMap2DClientBase::vf69() { return hbNotSupported(); }
int CGMap2DClientBase::vf70() { return hbNotSupported(); }
int CGMap2DClientBase::vf71() { return hbNotSupported(); }
int CGMap2DClientBase::vf72() { return hbNotSupported(); }
int CGMap2DClientBase::vf73() { return hbNotSupported(); }
int CGMap2DClientBase::vf74() { return hbNotSupported(); }
int CGMap2DClientBase::vf75() { return hbNotSupported(); }
int CGMap2DClientBase::vf76() { return hbNotSupported(); }
int CGMap2DClientBase::vf77() { return hbNotSupported(); }
int CGMap2DClientBase::vf78() { return hbNotSupported(); }
int CGMap2DClientBase::vf79() { return hbNotSupported(); }
int CGMap2DClientBase::vf80() { return hbNotSupported(); }
int CGMap2DClientBase::vf81() { return hbNotSupported(); }
int CGMap2DClientBase::vf82() { return hbNotSupported(); }
int CGMap2DClientBase::vf83() { return hbNotSupported(); }
int CGMap2DClientBase::vf84() { return hbNotSupported(); }
int CGMap2DClientBase::vf85() { return hbNotSupported(); }
int CGMap2DClientBase::vf86() { return hbNotSupported(); }
int CGMap2DClientBase::vf87() { return hbNotSupported(); }
int CGMap2DClientBase::vf88() { return hbNotSupported(); }
int CGMap2DClientBase::vf89() { return hbNotSupported(); }
int CGMap2DClientBase::vf90() { return hbNotSupported(); }
int CGMap2DClientBase::vf91() { return hbNotSupported(); }
int CGMap2DClientBase::vf92() { return hbNotSupported(); }
int CGMap2DClientBase::vf93() { return hbNotSupported(); }
int CGMap2DClientBase::vf94() { return hbNotSupported(); }
int CGMap2DClientBase::vf95() { return hbNotSupported(); }
int CGMap2DClientBase::vf96() { return hbNotSupported(); }
int CGMap2DClientBase::vf97() { return hbNotSupported(); }
int CGMap2DClientBase::vf98() { return hbNotSupported(); }
int CGMap2DClientBase::vf99() { return hbNotSupported(); }
int CGMap2DClientBase::vf100() { return hbNotSupported(); }
int CGMap2DClientBase::vf101() { return hbNotSupported(); }
int CGMap2DClientBase::vf102() { return hbNotSupported(); }
int CGMap2DClientBase::vf103() { return hbNotSupported(); }
int CGMap2DClientBase::vf104() { return hbNotSupported(); }
void CGMap2DClientBase::notify1() {}
void CGMap2DClientBase::notify2() {}
