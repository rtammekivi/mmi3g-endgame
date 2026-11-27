/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSGMostSubsystemClientBaseC2EPv=0x08dd3444 _ZN26CSGMostSubsystemClientBaseD2Ev=0x08dd34b0 _ZN26CSGMostSubsystemClientBaseD1Ev=0x08dd3530 _ZN26CSGMostSubsystemClientBaseD0Ev=0x08dd35b0 _ZThn16_N26CSGMostSubsystemClientBaseD1Ev=0x08dd3524 _ZThn16_N26CSGMostSubsystemClientBaseD0Ev=0x08dd35a4 _ZThn16_N26CSGMostSubsystemClientBase7notify1Ev=0x08dd369c _ZThn16_N26CSGMostSubsystemClientBase7notify2Ev=0x08dd36b8 _ZTV26CSGMostSubsystemClientBase=0x09852300 _ZN18CHBClient_08dd412cC2Ev=0x08dd412c _ZN18CHBClient_08dd412cD2Ev=0x08dd4150 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGMostSubsystemClientBase.h"

extern const char sourceFile[] __asm__("s_0985233c");

CSGMostSubsystemClientBase::CSGMostSubsystemClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGMostSubsystemClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGMostSubsystemClientBase::~CSGMostSubsystemClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGMostSubsystemClientBase::request(int id, bool start)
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

int CSGMostSubsystemClientBase::vf3() { return hbNotSupported(); }
int CSGMostSubsystemClientBase::vf4() { return hbNotSupported(); }
void CSGMostSubsystemClientBase::notify1() {}
void CSGMostSubsystemClientBase::notify2() {}
