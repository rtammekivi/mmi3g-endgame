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

void CHBMOSTServiceBrokerClientBase::vf3(const CHBMOSTServiceTable &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf4(const CHBMOSTInstanceNotice &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf5(const CHBMOSTServiceChangeNotice &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf6(const CHBMOSTServiceChangeNotice &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf7(const CHBMOSTServiceTable &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf8(const CHBMOSTServiceTable &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf9(const CHBMOSTReadyNodes &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf10(const CHBMOSTNodeStates &, const CHBMOSTAttributeState &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf11(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf12(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf13(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf14() { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf15(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf16() { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf17(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf18(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf19(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf20(const CHBMOSTServiceTable &, const CHBMOSTServiceTable &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf21(const CHBMOSTServiceTable &, const CHBMOSTServiceTable &) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf22(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf23(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf24(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf25(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf26(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf27(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf28(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::vf29(int) { hbNotSupported(); }
void CHBMOSTServiceBrokerClientBase::notify1() {}
void CHBMOSTServiceBrokerClientBase::notify2() {}
