/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CSPBTHSPresCtrlClientBaseC2EPv=0x091b5100 _ZN25CSPBTHSPresCtrlClientBaseD2Ev=0x091b516c _ZN25CSPBTHSPresCtrlClientBaseD1Ev=0x091b51ec _ZN25CSPBTHSPresCtrlClientBaseD0Ev=0x091b526c _ZThn16_N25CSPBTHSPresCtrlClientBaseD1Ev=0x091b51e0 _ZThn16_N25CSPBTHSPresCtrlClientBaseD0Ev=0x091b5260 _ZThn16_N25CSPBTHSPresCtrlClientBase7notify1Ev=0x091b5394 _ZThn16_N25CSPBTHSPresCtrlClientBase7notify2Ev=0x091b53b0 _ZTV25CSPBTHSPresCtrlClientBase=0x099d9e08 _ZN18CHBClient_091b6150C2Ev=0x091b6150 _ZN18CHBClient_091b6150D2Ev=0x091b6174 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPBTHSPresCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_099d9e50");

CSPBTHSPresCtrlClientBase::CSPBTHSPresCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPBTHSPresCtrlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPBTHSPresCtrlClientBase::~CSPBTHSPresCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPBTHSPresCtrlClientBase::request(int id, bool start)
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

int CSPBTHSPresCtrlClientBase::vf3() { return hbNotSupported(); }
int CSPBTHSPresCtrlClientBase::vf4() { return hbNotSupported(); }
int CSPBTHSPresCtrlClientBase::vf5() { return hbNotSupported(); }
int CSPBTHSPresCtrlClientBase::vf6() { return hbNotSupported(); }
int CSPBTHSPresCtrlClientBase::vf7() { return hbNotSupported(); }
void CSPBTHSPresCtrlClientBase::notify1() {}
void CSPBTHSPresCtrlClientBase::notify2() {}
