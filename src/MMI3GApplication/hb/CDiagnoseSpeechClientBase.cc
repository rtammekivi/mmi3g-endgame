/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CDiagnoseSpeechClientBaseC2EPv=0x09082f84 _ZN25CDiagnoseSpeechClientBaseD2Ev=0x09082ff0 _ZN25CDiagnoseSpeechClientBaseD1Ev=0x09083070 _ZN25CDiagnoseSpeechClientBaseD0Ev=0x090830f0 _ZThn16_N25CDiagnoseSpeechClientBaseD1Ev=0x09083064 _ZThn16_N25CDiagnoseSpeechClientBaseD0Ev=0x090830e4 _ZThn16_N25CDiagnoseSpeechClientBase7notify1Ev=0x090833f8 _ZThn16_N25CDiagnoseSpeechClientBase7notify2Ev=0x09083414 _ZTV25CDiagnoseSpeechClientBase=0x0998ead4 _ZN18CHBClient_090859e8C2Ev=0x090859e8 _ZN18CHBClient_090859e8D2Ev=0x09085a0c _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CDiagnoseSpeechClientBase.h"

extern const char sourceFile[] __asm__("s_0998eb7c");

CDiagnoseSpeechClientBase::CDiagnoseSpeechClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CDiagnoseSpeechClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CDiagnoseSpeechClientBase::~CDiagnoseSpeechClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CDiagnoseSpeechClientBase::request(int id, bool start)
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

int CDiagnoseSpeechClientBase::vf3() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf4() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf5() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf6() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf7() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf8() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf9() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf10() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf11() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf12() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf13() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf14() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf15() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf16() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf17() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf18() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf19() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf20() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf21() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf22() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf23() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf24() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf25() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf26() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf27() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf28() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf29() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf30() { return hbNotSupported(); }
int CDiagnoseSpeechClientBase::vf31() { return hbNotSupported(); }
void CDiagnoseSpeechClientBase::notify1() {}
void CDiagnoseSpeechClientBase::notify2() {}
