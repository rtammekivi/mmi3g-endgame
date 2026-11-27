/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN27CSPHAMEngineeringClientBaseC2EPv=0x09128344 _ZN27CSPHAMEngineeringClientBaseD2Ev=0x091283b0 _ZN27CSPHAMEngineeringClientBaseD1Ev=0x09128430 _ZN27CSPHAMEngineeringClientBaseD0Ev=0x091284b0 _ZThn16_N27CSPHAMEngineeringClientBaseD1Ev=0x09128424 _ZThn16_N27CSPHAMEngineeringClientBaseD0Ev=0x091284a4 _ZThn16_N27CSPHAMEngineeringClientBase7notify1Ev=0x091286a0 _ZThn16_N27CSPHAMEngineeringClientBase7notify2Ev=0x091286bc _ZTV27CSPHAMEngineeringClientBase=0x099d1e2c _ZN18CHBClient_09129b30C2Ev=0x09129b30 _ZN18CHBClient_09129b30D2Ev=0x09129b54 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHAMEngineeringClientBase.h"

extern const char sourceFile[] __asm__("s_099d1e9c");

CSPHAMEngineeringClientBase::CSPHAMEngineeringClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHAMEngineeringClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHAMEngineeringClientBase::~CSPHAMEngineeringClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHAMEngineeringClientBase::request(int id, bool start)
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

int CSPHAMEngineeringClientBase::vf3() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf4() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf5() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf6() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf7() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf8() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf9() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf10() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf11() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf12() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf13() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf14() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf15() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf16() { return hbNotSupported(); }
int CSPHAMEngineeringClientBase::vf17() { return hbNotSupported(); }
void CSPHAMEngineeringClientBase::notify1() {}
void CSPHAMEngineeringClientBase::notify2() {}
