/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSGPersistencyClientBaseC2EPv=0x08528894 _ZN24CSGPersistencyClientBaseD2Ev=0x08528900 _ZN24CSGPersistencyClientBaseD1Ev=0x08528980 _ZN24CSGPersistencyClientBaseD0Ev=0x08528a00 _ZThn16_N24CSGPersistencyClientBaseD1Ev=0x08528974 _ZThn16_N24CSGPersistencyClientBaseD0Ev=0x085289f4 _ZThn16_N24CSGPersistencyClientBase7notify1Ev=0x08528b44 _ZThn16_N24CSGPersistencyClientBase7notify2Ev=0x08528b60 _ZTV24CSGPersistencyClientBase=0x0954f498 _ZN18CHBClient_08529de0C2Ev=0x08529de0 _ZN18CHBClient_08529de0D2Ev=0x08529e04 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGPersistencyClientBase.h"

extern const char sourceFile[] __asm__("s_0954f4f4");

CSGPersistencyClientBase::CSGPersistencyClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGPersistencyClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGPersistencyClientBase::~CSGPersistencyClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

int CSGPersistencyClientBase::vf3() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf4() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf5() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf6() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf7() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf8() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf9() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf10() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf11() { return hbNotSupported(); }
int CSGPersistencyClientBase::vf12() { return hbNotSupported(); }
void CSGPersistencyClientBase::notify1() {}
void CSGPersistencyClientBase::notify2() {}
