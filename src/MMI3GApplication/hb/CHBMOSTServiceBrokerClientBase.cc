/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN30CHBMOSTServiceBrokerClientBaseC2EPv=0x08089834 _ZN30CHBMOSTServiceBrokerClientBaseD2Ev=0x080898a0 _ZThn16_N30CHBMOSTServiceBrokerClientBaseD1Ev=0x08089914 _ZN30CHBMOSTServiceBrokerClientBaseD1Ev=0x08089920 _ZThn16_N30CHBMOSTServiceBrokerClientBaseD0Ev=0x08089994 _ZN30CHBMOSTServiceBrokerClientBaseD0Ev=0x080899a0 _ZThn16_N30CHBMOSTServiceBrokerClientBase7notify1Ev=0x08089c80 _ZThn16_N30CHBMOSTServiceBrokerClientBase7notify2Ev=0x08089c9c _ZTV30CHBMOSTServiceBrokerClientBase=0x093d6e20 _ZN18CHBClient_093d6fb8C2Ev=0x0808adb8 _ZN18CHBClient_093d6fb8D2Ev=0x0808addc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CHBMOSTServiceBrokerClientBase.h"

extern const char sourceFile[] __asm__("s_093d6ec0");

CHBMOSTServiceBrokerClientBase::CHBMOSTServiceBrokerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CHBMOSTServiceBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CHBMOSTServiceBrokerClientBase::~CHBMOSTServiceBrokerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CHBMOSTServiceBrokerClientBase::request(int id, bool start)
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

int CHBMOSTServiceBrokerClientBase::vf3() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf4() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf5() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf6() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf7() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf8() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf9() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf10() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf11() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf12() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf13() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf14() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf15() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf16() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf17() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf18() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf19() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf20() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf21() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf22() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf23() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf24() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf25() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf26() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf27() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf28() { return hbNotSupported(); }
int CHBMOSTServiceBrokerClientBase::vf29() { return hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::notify1() {}
void CHBMOSTServiceBrokerClientBase::notify2() {}
