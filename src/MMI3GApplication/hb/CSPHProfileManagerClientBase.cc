/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSPHProfileManagerClientBaseC2EPv=0x0919e090 _ZN28CSPHProfileManagerClientBaseD2Ev=0x0919e0fc _ZN28CSPHProfileManagerClientBaseD1Ev=0x0919e17c _ZN28CSPHProfileManagerClientBaseD0Ev=0x0919e1fc _ZThn16_N28CSPHProfileManagerClientBaseD1Ev=0x0919e170 _ZThn16_N28CSPHProfileManagerClientBaseD0Ev=0x0919e1f0 _ZThn16_N28CSPHProfileManagerClientBase7notify1Ev=0x0919e57c _ZThn16_N28CSPHProfileManagerClientBase7notify2Ev=0x0919e598 _ZTV28CSPHProfileManagerClientBase=0x099d8ae8 _ZN18CHBClient_091a0db4C2Ev=0x091a0db4 _ZN18CHBClient_091a0db4D2Ev=0x091a0dd8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHProfileManagerClientBase.h"

extern const char sourceFile[] __asm__("s_099d8ba8");

CSPHProfileManagerClientBase::CSPHProfileManagerClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHProfileManagerClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHProfileManagerClientBase::~CSPHProfileManagerClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHProfileManagerClientBase::request(int id, bool start)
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

int CSPHProfileManagerClientBase::vf3() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf4() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf5() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf6() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf7() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf8() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf9() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf10() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf11() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf12() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf13() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf14() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf15() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf16() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf17() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf18() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf19() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf20() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf21() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf22() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf23() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf24() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf25() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf26() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf27() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf28() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf29() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf30() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf31() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf32() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf33() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf34() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf35() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf36() { return hbNotSupported(); }
int CSPHProfileManagerClientBase::vf37() { return hbNotSupported(); }
void CSPHProfileManagerClientBase::notify1() {}
void CSPHProfileManagerClientBase::notify2() {}
