/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN32CDiagnoseSpeechServiceClientBaseC2EPv=0x09086760 _ZN32CDiagnoseSpeechServiceClientBaseD2Ev=0x090867cc _ZN32CDiagnoseSpeechServiceClientBaseD1Ev=0x0908684c _ZN32CDiagnoseSpeechServiceClientBaseD0Ev=0x090868cc _ZThn16_N32CDiagnoseSpeechServiceClientBaseD1Ev=0x09086840 _ZThn16_N32CDiagnoseSpeechServiceClientBaseD0Ev=0x090868c0 _ZThn16_N32CDiagnoseSpeechServiceClientBase7notify1Ev=0x09086ae4 _ZThn16_N32CDiagnoseSpeechServiceClientBase7notify2Ev=0x09086b00 _ZTV32CDiagnoseSpeechServiceClientBase=0x0998ee38 _ZN18CHBClient_09087facC2Ev=0x09087fac _ZN18CHBClient_09087facD2Ev=0x09087fd0 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CDiagnoseSpeechServiceClientBase.h"

extern const char sourceFile[] __asm__("s_0998eeb0");

CDiagnoseSpeechServiceClientBase::CDiagnoseSpeechServiceClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CDiagnoseSpeechServiceClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CDiagnoseSpeechServiceClientBase::~CDiagnoseSpeechServiceClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CDiagnoseSpeechServiceClientBase::request(int id, bool start)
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

int CDiagnoseSpeechServiceClientBase::vf3() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf4() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf5() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf6() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf7() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf8() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf9() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf10() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf11() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf12() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf13() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf14() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf15() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf16() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf17() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf18() { return hbNotSupported(); }
int CDiagnoseSpeechServiceClientBase::vf19() { return hbNotSupported(); }
void CDiagnoseSpeechServiceClientBase::notify1() {}
void CDiagnoseSpeechServiceClientBase::notify2() {}
