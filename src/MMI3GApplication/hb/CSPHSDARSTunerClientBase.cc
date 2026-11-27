/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSPHSDARSTunerClientBaseC2EPv=0x0871b148 _ZN24CSPHSDARSTunerClientBaseD2Ev=0x0871b1b4 _ZN24CSPHSDARSTunerClientBaseD1Ev=0x0871b234 _ZN24CSPHSDARSTunerClientBaseD0Ev=0x0871b2b4 _ZThn16_N24CSPHSDARSTunerClientBaseD1Ev=0x0871b228 _ZThn16_N24CSPHSDARSTunerClientBaseD0Ev=0x0871b2a8 _ZThn16_N24CSPHSDARSTunerClientBase7notify1Ev=0x0871b4b8 _ZThn16_N24CSPHSDARSTunerClientBase7notify2Ev=0x0871b4d4 _ZTV24CSPHSDARSTunerClientBase=0x095d84ec _ZN18CHBClient_0871c598C2Ev=0x0871c598 _ZN18CHBClient_0871c598D2Ev=0x0871c5bc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHSDARSTunerClientBase.h"

extern const char sourceFile[] __asm__("s_095d8560");

CSPHSDARSTunerClientBase::CSPHSDARSTunerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHSDARSTunerClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHSDARSTunerClientBase::~CSPHSDARSTunerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHSDARSTunerClientBase::request(int id, bool start)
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

int CSPHSDARSTunerClientBase::vf3() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf4() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf5() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf6() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf7() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf8() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf9() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf10() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf11() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf12() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf13() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf14() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf15() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf16() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf17() { return hbNotSupported(); }
int CSPHSDARSTunerClientBase::vf18() { return hbNotSupported(); }
void CSPHSDARSTunerClientBase::notify1() {}
void CSPHSDARSTunerClientBase::notify2() {}
