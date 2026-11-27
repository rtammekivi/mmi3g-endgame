/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSGErrorMemoryCtrlClientBaseC2EPv=0x0902b4ac _ZN28CSGErrorMemoryCtrlClientBaseD2Ev=0x0902b518 _ZN28CSGErrorMemoryCtrlClientBaseD1Ev=0x0902b598 _ZN28CSGErrorMemoryCtrlClientBaseD0Ev=0x0902b618 _ZThn16_N28CSGErrorMemoryCtrlClientBaseD1Ev=0x0902b58c _ZThn16_N28CSGErrorMemoryCtrlClientBaseD0Ev=0x0902b60c _ZThn16_N28CSGErrorMemoryCtrlClientBase7notify1Ev=0x0804aed4 _ZThn16_N28CSGErrorMemoryCtrlClientBase7notify2Ev=0x0804aed4 _ZTV28CSGErrorMemoryCtrlClientBase=0x0997c868 _ZN18CHBClient_0902ce50C2Ev=0x0902ce50 _ZN18CHBClient_0902ce50D2Ev=0x0902ce74 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGErrorMemoryCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_0997c8e0");

CSGErrorMemoryCtrlClientBase::CSGErrorMemoryCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGErrorMemoryCtrlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGErrorMemoryCtrlClientBase::~CSGErrorMemoryCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGErrorMemoryCtrlClientBase::vf3() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf4() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf5() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf6() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf7() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf8() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf9() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf10() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf11() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf12() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf13() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf14() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf15() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf16() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf17() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf18() { return hbNotSupported(); }
int CSGErrorMemoryCtrlClientBase::vf19() { return hbNotSupported(); }
