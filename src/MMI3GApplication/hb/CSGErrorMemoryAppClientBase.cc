/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN27CSGErrorMemoryAppClientBaseC2EPv=0x09029b84 _ZN27CSGErrorMemoryAppClientBaseD2Ev=0x09029bf0 _ZN27CSGErrorMemoryAppClientBaseD1Ev=0x09029c70 _ZN27CSGErrorMemoryAppClientBaseD0Ev=0x09029cf0 _ZThn16_N27CSGErrorMemoryAppClientBaseD1Ev=0x09029c64 _ZThn16_N27CSGErrorMemoryAppClientBaseD0Ev=0x09029ce4 _ZThn16_N27CSGErrorMemoryAppClientBase7notify1Ev=0x0804aed4 _ZThn16_N27CSGErrorMemoryAppClientBase7notify2Ev=0x0804aed4 _ZTV27CSGErrorMemoryAppClientBase=0x0997c604 _ZN18CHBClient_0902aad8C2Ev=0x0902aad8 _ZN18CHBClient_0902aad8D2Ev=0x0902aafc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGErrorMemoryAppClientBase.h"

extern const char sourceFile[] __asm__("s_0997c648");

CSGErrorMemoryAppClientBase::CSGErrorMemoryAppClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGErrorMemoryAppClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGErrorMemoryAppClientBase::~CSGErrorMemoryAppClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGErrorMemoryAppClientBase::vf3() { return hbNotSupported(); }
int CSGErrorMemoryAppClientBase::vf4() { return hbNotSupported(); }
int CSGErrorMemoryAppClientBase::vf5() { return hbNotSupported(); }
int CSGErrorMemoryAppClientBase::vf6() { return hbNotSupported(); }
