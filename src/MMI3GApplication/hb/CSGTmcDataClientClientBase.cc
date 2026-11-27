/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSGTmcDataClientClientBaseC2EPv=0x080ef2e0 _ZN26CSGTmcDataClientClientBaseD2Ev=0x080ef34c _ZN26CSGTmcDataClientClientBaseD1Ev=0x080ef3cc _ZN26CSGTmcDataClientClientBaseD0Ev=0x080ef44c _ZThn16_N26CSGTmcDataClientClientBaseD1Ev=0x080ef3c0 _ZThn16_N26CSGTmcDataClientClientBaseD0Ev=0x080ef440 _ZThn16_N26CSGTmcDataClientClientBase7notify1Ev=0x080ef5c4 _ZThn16_N26CSGTmcDataClientClientBase7notify2Ev=0x080ef5e0 _ZTV26CSGTmcDataClientClientBase=0x093e6810 _ZN18CHBClient_080f08d4C2Ev=0x080f08d4 _ZN18CHBClient_080f08d4D2Ev=0x080f08f8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTmcDataClientClientBase.h"

extern const char sourceFile[] __asm__("s_093e6868");

CSGTmcDataClientClientBase::CSGTmcDataClientClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTmcDataClientClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTmcDataClientClientBase::~CSGTmcDataClientClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGTmcDataClientClientBase::request(int id, bool start)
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

int CSGTmcDataClientClientBase::vf3() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf4() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf5() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf6() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf7() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf8() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf9() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf10() { return hbNotSupported(); }
int CSGTmcDataClientClientBase::vf11() { return hbNotSupported(); }
void CSGTmcDataClientClientBase::notify1() {}
void CSGTmcDataClientClientBase::notify2() {}
