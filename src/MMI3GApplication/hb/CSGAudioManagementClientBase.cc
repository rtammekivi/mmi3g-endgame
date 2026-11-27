/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSGAudioManagementClientBaseC2EPv=0x08f80ba0 _ZN28CSGAudioManagementClientBaseD2Ev=0x08f80c0c _ZN28CSGAudioManagementClientBaseD1Ev=0x08f80c8c _ZN28CSGAudioManagementClientBaseD0Ev=0x08f80d0c _ZThn16_N28CSGAudioManagementClientBaseD1Ev=0x08f80c80 _ZThn16_N28CSGAudioManagementClientBaseD0Ev=0x08f80d00 _ZThn16_N28CSGAudioManagementClientBase7notify1Ev=0x08f81170 _ZThn16_N28CSGAudioManagementClientBase7notify2Ev=0x08f8118c _ZTV28CSGAudioManagementClientBase=0x09936de0 _ZN18CHBClient_08391a80C2Ev=0x08391a80 _ZN18CHBClient_08391a80D2Ev=0x08391aa4 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGAudioManagementClientBase.h"

extern const char sourceFile[] __asm__("s_09936edc");

CSGAudioManagementClientBase::CSGAudioManagementClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGAudioManagementClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGAudioManagementClientBase::~CSGAudioManagementClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGAudioManagementClientBase::vf3() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf4() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf5() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf6() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf7() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf8() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf9() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf10() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf11() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf12() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf13() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf14() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf15() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf16() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf17() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf18() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf19() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf20() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf21() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf22() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf23() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf24() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf25() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf26() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf27() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf28() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf29() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf30() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf31() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf32() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf33() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf34() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf35() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf36() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf37() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf38() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf39() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf40() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf41() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf42() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf43() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf44() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf45() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf46() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf47() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf48() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf49() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf50() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf51() { return hbNotSupported(); }
int CSGAudioManagementClientBase::vf52() { return hbNotSupported(); }
void CSGAudioManagementClientBase::notify1() {}
void CSGAudioManagementClientBase::notify2() {}
