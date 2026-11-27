/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSGMediaDetectorClientBaseC2EPv=0x08fb6ff0 _ZN26CSGMediaDetectorClientBaseD2Ev=0x08fb705c _ZN26CSGMediaDetectorClientBaseD1Ev=0x08fb70dc _ZN26CSGMediaDetectorClientBaseD0Ev=0x08fb715c _ZThn16_N26CSGMediaDetectorClientBaseD1Ev=0x08fb70d0 _ZThn16_N26CSGMediaDetectorClientBaseD0Ev=0x08fb7150 _ZThn16_N26CSGMediaDetectorClientBase7notify1Ev=0x08fb7270 _ZThn16_N26CSGMediaDetectorClientBase7notify2Ev=0x08fb728c _ZTV26CSGMediaDetectorClientBase=0x0995223c _ZN18CHBClient_08468e84C2Ev=0x08468e84 _ZN18CHBClient_08468e84D2Ev=0x08468ea8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGMediaDetectorClientBase.h"

extern const char sourceFile[] __asm__("s_09952280");

CSGMediaDetectorClientBase::CSGMediaDetectorClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGMediaDetectorClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGMediaDetectorClientBase::~CSGMediaDetectorClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGMediaDetectorClientBase::request(int id, bool start)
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

int CSGMediaDetectorClientBase::vf3() { return hbNotSupported(); }
int CSGMediaDetectorClientBase::vf4() { return hbNotSupported(); }
int CSGMediaDetectorClientBase::vf5() { return hbNotSupported(); }
int CSGMediaDetectorClientBase::vf6() { return hbNotSupported(); }
void CSGMediaDetectorClientBase::notify1() {}
void CSGMediaDetectorClientBase::notify2() {}
