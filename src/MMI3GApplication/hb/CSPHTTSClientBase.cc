/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CSPHTTSClientBaseC2EPv=0x0873726c _ZN17CSPHTTSClientBaseD2Ev=0x087372d8 _ZN17CSPHTTSClientBaseD1Ev=0x08737358 _ZN17CSPHTTSClientBaseD0Ev=0x087373d8 _ZThn16_N17CSPHTTSClientBaseD1Ev=0x0873734c _ZThn16_N17CSPHTTSClientBaseD0Ev=0x087373cc _ZThn16_N17CSPHTTSClientBase7notify1Ev=0x087376e0 _ZThn16_N17CSPHTTSClientBase7notify2Ev=0x087376fc _ZTV17CSPHTTSClientBase=0x095d9dd4 _ZN18CHBClient_087386a8C2Ev=0x087386a8 _ZN18CHBClient_087386a8D2Ev=0x087386cc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHTTSClientBase.h"

extern const char sourceFile[] __asm__("s_095d9e7c");

CSPHTTSClientBase::CSPHTTSClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHTTSClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHTTSClientBase::~CSPHTTSClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHTTSClientBase::request(int id, bool start)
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

int CSPHTTSClientBase::vf3() { return hbNotSupported(); }
int CSPHTTSClientBase::vf4() { return hbNotSupported(); }
int CSPHTTSClientBase::vf5() { return hbNotSupported(); }
int CSPHTTSClientBase::vf6() { return hbNotSupported(); }
int CSPHTTSClientBase::vf7() { return hbNotSupported(); }
int CSPHTTSClientBase::vf8() { return hbNotSupported(); }
int CSPHTTSClientBase::vf9() { return hbNotSupported(); }
int CSPHTTSClientBase::vf10() { return hbNotSupported(); }
int CSPHTTSClientBase::vf11() { return hbNotSupported(); }
int CSPHTTSClientBase::vf12() { return hbNotSupported(); }
int CSPHTTSClientBase::vf13() { return hbNotSupported(); }
int CSPHTTSClientBase::vf14() { return hbNotSupported(); }
int CSPHTTSClientBase::vf15() { return hbNotSupported(); }
int CSPHTTSClientBase::vf16() { return hbNotSupported(); }
int CSPHTTSClientBase::vf17() { return hbNotSupported(); }
int CSPHTTSClientBase::vf18() { return hbNotSupported(); }
int CSPHTTSClientBase::vf19() { return hbNotSupported(); }
int CSPHTTSClientBase::vf20() { return hbNotSupported(); }
int CSPHTTSClientBase::vf21() { return hbNotSupported(); }
int CSPHTTSClientBase::vf22() { return hbNotSupported(); }
int CSPHTTSClientBase::vf23() { return hbNotSupported(); }
int CSPHTTSClientBase::vf24() { return hbNotSupported(); }
int CSPHTTSClientBase::vf25() { return hbNotSupported(); }
int CSPHTTSClientBase::vf26() { return hbNotSupported(); }
int CSPHTTSClientBase::vf27() { return hbNotSupported(); }
int CSPHTTSClientBase::vf28() { return hbNotSupported(); }
int CSPHTTSClientBase::vf29() { return hbNotSupported(); }
int CSPHTTSClientBase::vf30() { return hbNotSupported(); }
int CSPHTTSClientBase::vf31() { return hbNotSupported(); }
void CSPHTTSClientBase::notify1() {}
void CSPHTTSClientBase::notify2() {}
