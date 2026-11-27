/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSCradleDiagnoseClientBaseC2EPv=0x09199804 _ZN26CSCradleDiagnoseClientBaseD2Ev=0x09199870 _ZN26CSCradleDiagnoseClientBaseD1Ev=0x091998f0 _ZN26CSCradleDiagnoseClientBaseD0Ev=0x09199970 _ZThn16_N26CSCradleDiagnoseClientBaseD1Ev=0x091998e4 _ZThn16_N26CSCradleDiagnoseClientBaseD0Ev=0x09199964 _ZThn16_N26CSCradleDiagnoseClientBase7notify1Ev=0x09199afc _ZThn16_N26CSCradleDiagnoseClientBase7notify2Ev=0x09199b18 _ZTV26CSCradleDiagnoseClientBase=0x099d8534 _ZN18CHBClient_0919ad04C2Ev=0x0919ad04 _ZN18CHBClient_0919ad04D2Ev=0x0919ad28 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSCradleDiagnoseClientBase.h"

extern const char sourceFile[] __asm__("s_099d8590");

CSCradleDiagnoseClientBase::CSCradleDiagnoseClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSCradleDiagnoseClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSCradleDiagnoseClientBase::~CSCradleDiagnoseClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSCradleDiagnoseClientBase::request(int id, bool start)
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

int CSCradleDiagnoseClientBase::vf3() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf4() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf5() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf6() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf7() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf8() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf9() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf10() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf11() { return hbNotSupported(); }
int CSCradleDiagnoseClientBase::vf12() { return hbNotSupported(); }
void CSCradleDiagnoseClientBase::notify1() {}
void CSCradleDiagnoseClientBase::notify2() {}
