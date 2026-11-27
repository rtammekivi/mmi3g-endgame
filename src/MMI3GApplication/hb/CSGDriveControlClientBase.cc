/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CSGDriveControlClientBaseC2EPv=0x08449074 _ZN25CSGDriveControlClientBaseD2Ev=0x084490e0 _ZN25CSGDriveControlClientBaseD1Ev=0x08449160 _ZN25CSGDriveControlClientBaseD0Ev=0x084491e0 _ZThn16_N25CSGDriveControlClientBaseD1Ev=0x08449154 _ZThn16_N25CSGDriveControlClientBaseD0Ev=0x084491d4 _ZThn16_N25CSGDriveControlClientBase7notify1Ev=0x08449434 _ZThn16_N25CSGDriveControlClientBase7notify2Ev=0x08449450 _ZTV25CSGDriveControlClientBase=0x0951b560 _ZN18CHBClient_0844aa00C2Ev=0x0844aa00 _ZN18CHBClient_0844aa00D2Ev=0x0844aa24 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGDriveControlClientBase.h"

extern const char sourceFile[] __asm__("s_0951b5e4");

CSGDriveControlClientBase::CSGDriveControlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGDriveControlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGDriveControlClientBase::~CSGDriveControlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGDriveControlClientBase::request(int id, bool start)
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

int CSGDriveControlClientBase::vf3() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf4() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf5() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf6() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf7() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf8() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf9() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf10() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf11() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf12() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf13() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf14() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf15() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf16() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf17() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf18() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf19() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf20() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf21() { return hbNotSupported(); }
int CSGDriveControlClientBase::vf22() { return hbNotSupported(); }
void CSGDriveControlClientBase::notify1() {}
void CSGDriveControlClientBase::notify2() {}
