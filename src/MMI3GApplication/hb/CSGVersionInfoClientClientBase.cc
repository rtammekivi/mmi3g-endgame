/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN30CSGVersionInfoClientClientBaseC2EPv=0x08fb9404 _ZN30CSGVersionInfoClientClientBaseD2Ev=0x08fb9470 _ZN30CSGVersionInfoClientClientBaseD1Ev=0x08fb94f0 _ZN30CSGVersionInfoClientClientBaseD0Ev=0x08fb9570 _ZThn16_N30CSGVersionInfoClientClientBaseD1Ev=0x08fb94e4 _ZThn16_N30CSGVersionInfoClientClientBaseD0Ev=0x08fb9564 _ZThn16_N30CSGVersionInfoClientClientBase7notify1Ev=0x08fb9628 _ZThn16_N30CSGVersionInfoClientClientBase7notify2Ev=0x08fb9644 _ZTV30CSGVersionInfoClientClientBase=0x09952578 _ZN18CHBClient_08fba4c4C2Ev=0x08fba4c4 _ZN18CHBClient_08fba4c4D2Ev=0x08fba4e8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGVersionInfoClientClientBase.h"

extern const char sourceFile[] __asm__("s_099525b8");

CSGVersionInfoClientClientBase::CSGVersionInfoClientClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGVersionInfoClientClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGVersionInfoClientClientBase::~CSGVersionInfoClientClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGVersionInfoClientClientBase::vf3() { return hbNotSupported(); }
int CSGVersionInfoClientClientBase::vf4() { return hbNotSupported(); }
int CSGVersionInfoClientClientBase::vf5() { return hbNotSupported(); }
void CSGVersionInfoClientClientBase::notify1() {}
void CSGVersionInfoClientClientBase::notify2() {}
