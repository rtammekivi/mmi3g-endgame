/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSGTmcWindowClientClientBaseC2EPv=0x080eb530 _ZN28CSGTmcWindowClientClientBaseD2Ev=0x080eb59c _ZN28CSGTmcWindowClientClientBaseD1Ev=0x080eb61c _ZN28CSGTmcWindowClientClientBaseD0Ev=0x080eb69c _ZThn16_N28CSGTmcWindowClientClientBaseD1Ev=0x080eb610 _ZThn16_N28CSGTmcWindowClientClientBaseD0Ev=0x080eb690 _ZThn16_N28CSGTmcWindowClientClientBase7notify1Ev=0x080eb814 _ZThn16_N28CSGTmcWindowClientClientBase7notify2Ev=0x080eb830 _ZTV28CSGTmcWindowClientClientBase=0x093e646c _ZN18CHBClient_080ec4b8C2Ev=0x080ec4b8 _ZN18CHBClient_080ec4b8D2Ev=0x080ec4dc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGTmcWindowClientClientBase.h"

extern const char sourceFile[] __asm__("s_093e64c4");

CSGTmcWindowClientClientBase::CSGTmcWindowClientClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGTmcWindowClientClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGTmcWindowClientClientBase::~CSGTmcWindowClientClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGTmcWindowClientClientBase::request(int id, bool start)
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

int CSGTmcWindowClientClientBase::vf3() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf4() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf5() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf6() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf7() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf8() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf9() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf10() { return hbNotSupported(); }
int CSGTmcWindowClientClientBase::vf11() { return hbNotSupported(); }
void CSGTmcWindowClientClientBase::notify1() {}
void CSGTmcWindowClientClientBase::notify2() {}
