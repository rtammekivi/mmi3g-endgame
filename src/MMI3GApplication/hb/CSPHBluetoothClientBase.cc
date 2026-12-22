/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPHBluetoothClientBaseC2EPv=0x0913334c _ZN23CSPHBluetoothClientBaseD2Ev=0x091333b8 _ZN23CSPHBluetoothClientBaseD1Ev=0x09133438 _ZN23CSPHBluetoothClientBaseD0Ev=0x091334b8 _ZThn16_N23CSPHBluetoothClientBaseD1Ev=0x0913342c _ZThn16_N23CSPHBluetoothClientBaseD0Ev=0x091334ac _ZThn16_N23CSPHBluetoothClientBase7notify1Ev=0x091338ec _ZThn16_N23CSPHBluetoothClientBase7notify2Ev=0x09133908 _ZTV23CSPHBluetoothClientBase=0x099d283c _ZN18CHBClient_09136e8cC2Ev=0x09136e8c _ZN18CHBClient_09136e8cD2Ev=0x09136eb0 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHBluetoothClientBase.h"

extern const char sourceFile[] __asm__("s_099d2920");

CSPHBluetoothClientBase::CSPHBluetoothClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHBluetoothClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHBluetoothClientBase::~CSPHBluetoothClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHBluetoothClientBase::request(int id, bool start)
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

int CSPHBluetoothClientBase::vf3() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf4() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf5() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf6() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf7() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf8() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf9() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf10() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf11() { return hbNotSupported(); }
void CSPHBluetoothClientBase::serviceRequested(const CBluetoothServiceRequest &request) { hbNotSupported(); }
int CSPHBluetoothClientBase::vf13() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf14() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf15() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf16() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf17() { return hbNotSupported(); }
void CSPHBluetoothClientBase::responseConnect(const CHBString &address, const CHBString &name, const int &service, const int &result) { hbNotSupported(); }
int CSPHBluetoothClientBase::vf19() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf20() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf21() { return hbNotSupported(); }
void CSPHBluetoothClientBase::responseDisconnect(const CHBString &address, const int &service, const int &result) { hbNotSupported(); }
int CSPHBluetoothClientBase::vf23() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf24() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf25() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf26() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf27() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf28() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf29() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf30() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf31() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf32() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf33() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf34() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf35() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf36() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf37() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf38() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf39() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf40() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf41() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf42() { return hbNotSupported(); }
void CSPHBluetoothClientBase::responseAcceptIncoming(const int &result) { hbNotSupported(); }
int CSPHBluetoothClientBase::vf44() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf45() { return hbNotSupported(); }
int CSPHBluetoothClientBase::vf46() { return hbNotSupported(); }
void CSPHBluetoothClientBase::notify1() {}
void CSPHBluetoothClientBase::notify2() {}
