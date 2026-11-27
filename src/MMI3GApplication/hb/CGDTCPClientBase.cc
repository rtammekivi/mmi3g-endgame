/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGDTCPClientBaseC2EPv=0x0844f8c4 _ZN16CGDTCPClientBaseD2Ev=0x0844f930 _ZN16CGDTCPClientBaseD1Ev=0x0844f9b0 _ZN16CGDTCPClientBaseD0Ev=0x0844fa30 _ZThn16_N16CGDTCPClientBaseD1Ev=0x0844f9a4 _ZThn16_N16CGDTCPClientBaseD0Ev=0x0844fa24 _ZThn16_N16CGDTCPClientBase7notify1Ev=0x0844fbec _ZThn16_N16CGDTCPClientBase7notify2Ev=0x0844fc08 _ZTV16CGDTCPClientBase=0x0951bc5c _ZN18CHBClient_08451b44C2Ev=0x08451b44 _ZN18CHBClient_08451b44D2Ev=0x08451b68 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CGDTCPClientBase.h"

extern const char sourceFile[] __asm__("s_0951bccc");

CGDTCPClientBase::CGDTCPClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CGDTCPClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CGDTCPClientBase::~CGDTCPClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CGDTCPClientBase::vf3() { return hbNotSupported(); }
int CGDTCPClientBase::vf4() { return hbNotSupported(); }
int CGDTCPClientBase::vf5() { return hbNotSupported(); }
int CGDTCPClientBase::vf6() { return hbNotSupported(); }
int CGDTCPClientBase::vf7() { return hbNotSupported(); }
int CGDTCPClientBase::vf8() { return hbNotSupported(); }
int CGDTCPClientBase::vf9() { return hbNotSupported(); }
int CGDTCPClientBase::vf11() { return hbNotSupported(); }
int CGDTCPClientBase::vf16() { return hbNotSupported(); }
int CGDTCPClientBase::vf17() { return hbNotSupported(); }
void CGDTCPClientBase::notify1() {}
void CGDTCPClientBase::notify2() {}
