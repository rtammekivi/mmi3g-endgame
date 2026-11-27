/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CSGBTTelephonyClientBaseC2EPv=0x08fb73a4 _ZN24CSGBTTelephonyClientBaseD2Ev=0x08fb7410 _ZN24CSGBTTelephonyClientBaseD1Ev=0x08fb7490 _ZN24CSGBTTelephonyClientBaseD0Ev=0x08fb7510 _ZThn16_N24CSGBTTelephonyClientBaseD1Ev=0x08fb7484 _ZThn16_N24CSGBTTelephonyClientBaseD0Ev=0x08fb7504 _ZThn16_N24CSGBTTelephonyClientBase7notify1Ev=0x08fb7638 _ZThn16_N24CSGBTTelephonyClientBase7notify2Ev=0x08fb7654 _ZTV24CSGBTTelephonyClientBase=0x099522a0 _ZN18CHBClient_08fb7cf4C2Ev=0x08fb7cf4 _ZN18CHBClient_08fb7cf4D2Ev=0x08fb7d18 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGBTTelephonyClientBase.h"

extern const char sourceFile[] __asm__("s_099522e8");

CSGBTTelephonyClientBase::CSGBTTelephonyClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGBTTelephonyClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGBTTelephonyClientBase::~CSGBTTelephonyClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGBTTelephonyClientBase::request(int id, bool start)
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

int CSGBTTelephonyClientBase::vf3() { return hbNotSupported(); }
int CSGBTTelephonyClientBase::vf4() { return hbNotSupported(); }
int CSGBTTelephonyClientBase::vf5() { return hbNotSupported(); }
int CSGBTTelephonyClientBase::vf6() { return hbNotSupported(); }
int CSGBTTelephonyClientBase::vf7() { return hbNotSupported(); }
void CSGBTTelephonyClientBase::notify1() {}
void CSGBTTelephonyClientBase::notify2() {}
