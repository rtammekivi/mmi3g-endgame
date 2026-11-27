/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN31CSGDTCPParamsProviderClientBaseC2EPv=0x0852a83c _ZN31CSGDTCPParamsProviderClientBaseD2Ev=0x0852a8a8 _ZN31CSGDTCPParamsProviderClientBaseD1Ev=0x0852a928 _ZN31CSGDTCPParamsProviderClientBaseD0Ev=0x0852a9a8 _ZThn16_N31CSGDTCPParamsProviderClientBaseD1Ev=0x0852a91c _ZThn16_N31CSGDTCPParamsProviderClientBaseD0Ev=0x0852a99c _ZThn16_N31CSGDTCPParamsProviderClientBase7notify1Ev=0x0852aa9c _ZThn16_N31CSGDTCPParamsProviderClientBase7notify2Ev=0x0852aab8 _ZTV31CSGDTCPParamsProviderClientBase=0x0954f714 _ZN18CHBClient_0852b2ecC2Ev=0x0852b2ec _ZN18CHBClient_0852b2ecD2Ev=0x0852b310 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGDTCPParamsProviderClientBase.h"

extern const char sourceFile[] __asm__("s_0954f760");

CSGDTCPParamsProviderClientBase::CSGDTCPParamsProviderClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGDTCPParamsProviderClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGDTCPParamsProviderClientBase::~CSGDTCPParamsProviderClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGDTCPParamsProviderClientBase::vf3() { return hbNotSupported(); }
int CSGDTCPParamsProviderClientBase::vf4() { return hbNotSupported(); }
int CSGDTCPParamsProviderClientBase::vf5() { return hbNotSupported(); }
int CSGDTCPParamsProviderClientBase::vf6() { return hbNotSupported(); }
int CSGDTCPParamsProviderClientBase::vf7() { return hbNotSupported(); }
int CSGDTCPParamsProviderClientBase::vf8() { return hbNotSupported(); }
void CSGDTCPParamsProviderClientBase::notify1() {}
void CSGDTCPParamsProviderClientBase::notify2() {}
