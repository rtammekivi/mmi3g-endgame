/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN18CSGVCardClientBaseC2EPv=0x08fddb44 _ZN18CSGVCardClientBaseD2Ev=0x08fddbb0 _ZN18CSGVCardClientBaseD1Ev=0x08fddc30 _ZN18CSGVCardClientBaseD0Ev=0x08fddcb0 _ZThn16_N18CSGVCardClientBaseD1Ev=0x08fddc24 _ZThn16_N18CSGVCardClientBaseD0Ev=0x08fddca4 _ZThn16_N18CSGVCardClientBase7notify1Ev=0x08fdde3c _ZThn16_N18CSGVCardClientBase7notify2Ev=0x08fdde58 _ZTV18CSGVCardClientBase=0x09970044 _ZN18CHBClient_08fde720C2Ev=0x08fde720 _ZN18CHBClient_08fde720D2Ev=0x08fde744 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGVCardClientBase.h"

extern const char sourceFile[] __asm__("s_099700a0");

CSGVCardClientBase::CSGVCardClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGVCardClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGVCardClientBase::~CSGVCardClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGVCardClientBase::request(int id, bool start)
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

int CSGVCardClientBase::vf3() { return hbNotSupported(); }
int CSGVCardClientBase::vf4() { return hbNotSupported(); }
int CSGVCardClientBase::vf5() { return hbNotSupported(); }
int CSGVCardClientBase::vf6() { return hbNotSupported(); }
int CSGVCardClientBase::vf7() { return hbNotSupported(); }
int CSGVCardClientBase::vf8() { return hbNotSupported(); }
int CSGVCardClientBase::vf9() { return hbNotSupported(); }
int CSGVCardClientBase::vf10() { return hbNotSupported(); }
int CSGVCardClientBase::vf11() { return hbNotSupported(); }
int CSGVCardClientBase::vf12() { return hbNotSupported(); }
void CSGVCardClientBase::notify1() {}
void CSGVCardClientBase::notify2() {}
