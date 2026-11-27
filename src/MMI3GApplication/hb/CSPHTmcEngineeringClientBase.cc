/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN28CSPHTmcEngineeringClientBaseC2EPv=0x0906cd00 _ZN28CSPHTmcEngineeringClientBaseD2Ev=0x0906cd6c _ZN28CSPHTmcEngineeringClientBaseD1Ev=0x0906cdec _ZN28CSPHTmcEngineeringClientBaseD0Ev=0x0906ce6c _ZThn16_N28CSPHTmcEngineeringClientBaseD1Ev=0x0906cde0 _ZThn16_N28CSPHTmcEngineeringClientBaseD0Ev=0x0906ce60 _ZThn16_N28CSPHTmcEngineeringClientBase7notify1Ev=0x0906cf60 _ZThn16_N28CSPHTmcEngineeringClientBase7notify2Ev=0x0906cf7c _ZTV28CSPHTmcEngineeringClientBase=0x0998bdcc _ZN18CHBClient_0906dc98C2Ev=0x0906dc98 _ZN18CHBClient_0906dc98D2Ev=0x0906dcbc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHTmcEngineeringClientBase.h"

extern const char sourceFile[] __asm__("s_0998be18");

CSPHTmcEngineeringClientBase::CSPHTmcEngineeringClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHTmcEngineeringClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHTmcEngineeringClientBase::~CSPHTmcEngineeringClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSPHTmcEngineeringClientBase::vf3() { return hbNotSupported(); }
int CSPHTmcEngineeringClientBase::vf4() { return hbNotSupported(); }
int CSPHTmcEngineeringClientBase::vf5() { return hbNotSupported(); }
int CSPHTmcEngineeringClientBase::vf6() { return hbNotSupported(); }
int CSPHTmcEngineeringClientBase::vf7() { return hbNotSupported(); }
int CSPHTmcEngineeringClientBase::vf8() { return hbNotSupported(); }
void CSPHTmcEngineeringClientBase::notify1() {}
void CSPHTmcEngineeringClientBase::notify2() {}
