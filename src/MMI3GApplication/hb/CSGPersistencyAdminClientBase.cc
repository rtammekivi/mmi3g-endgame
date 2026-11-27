/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN29CSGPersistencyAdminClientBaseC2EPv=0x0902fbd8 _ZN29CSGPersistencyAdminClientBaseD2Ev=0x0902fc44 _ZN29CSGPersistencyAdminClientBaseD1Ev=0x0902fcc4 _ZN29CSGPersistencyAdminClientBaseD0Ev=0x0902fd44 _ZThn16_N29CSGPersistencyAdminClientBaseD1Ev=0x0902fcb8 _ZThn16_N29CSGPersistencyAdminClientBaseD0Ev=0x0902fd38 _ZThn16_N29CSGPersistencyAdminClientBase7notify1Ev=0x0902ffa0 _ZThn16_N29CSGPersistencyAdminClientBase7notify2Ev=0x0902ffbc _ZTV29CSGPersistencyAdminClientBase=0x0997cf60 _ZN18CHBClient_09030e4cC2Ev=0x09030e4c _ZN18CHBClient_09030e4cD2Ev=0x09030e70 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGPersistencyAdminClientBase.h"

extern const char sourceFile[] __asm__("s_0997cff4");

CSGPersistencyAdminClientBase::CSGPersistencyAdminClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGPersistencyAdminClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGPersistencyAdminClientBase::~CSGPersistencyAdminClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGPersistencyAdminClientBase::vf3() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf4() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf5() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf6() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf7() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf8() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf9() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf10() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf11() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf12() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf13() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf14() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf15() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf16() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf17() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf18() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf19() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf20() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf21() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf22() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf23() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf24() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf25() { return hbNotSupported(); }
int CSGPersistencyAdminClientBase::vf26() { return hbNotSupported(); }
void CSGPersistencyAdminClientBase::notify1() {}
void CSGPersistencyAdminClientBase::notify2() {}
