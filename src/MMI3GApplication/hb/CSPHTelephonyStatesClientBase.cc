/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN29CSPHTelephonyStatesClientBaseC2EPv=0x091b69a4 _ZN29CSPHTelephonyStatesClientBaseD2Ev=0x091b6a10 _ZN29CSPHTelephonyStatesClientBaseD1Ev=0x091b6a90 _ZN29CSPHTelephonyStatesClientBaseD0Ev=0x091b6b10 _ZThn16_N29CSPHTelephonyStatesClientBaseD1Ev=0x091b6a84 _ZThn16_N29CSPHTelephonyStatesClientBaseD0Ev=0x091b6b04 _ZThn16_N29CSPHTelephonyStatesClientBase7notify1Ev=0x091b6c10 _ZThn16_N29CSPHTelephonyStatesClientBase7notify2Ev=0x091b6c2c _ZTV29CSPHTelephonyStatesClientBase=0x099da028 _ZN18CHBClient_091b780cC2Ev=0x091b780c _ZN18CHBClient_091b780cD2Ev=0x091b7830 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHTelephonyStatesClientBase.h"

extern const char sourceFile[] __asm__("s_099da068");

CSPHTelephonyStatesClientBase::CSPHTelephonyStatesClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHTelephonyStatesClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHTelephonyStatesClientBase::~CSPHTelephonyStatesClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHTelephonyStatesClientBase::request(int id, bool start)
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

int CSPHTelephonyStatesClientBase::vf3() { return hbNotSupported(); }
int CSPHTelephonyStatesClientBase::vf4() { return hbNotSupported(); }
int CSPHTelephonyStatesClientBase::vf5() { return hbNotSupported(); }
void CSPHTelephonyStatesClientBase::notify1() {}
void CSPHTelephonyStatesClientBase::notify2() {}
