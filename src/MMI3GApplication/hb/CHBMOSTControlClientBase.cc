/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CHBMOSTControlClientBaseC2EPv=0x08c5626c _ZN24CHBMOSTControlClientBaseD2Ev=0x08c562d8 _ZN24CHBMOSTControlClientBaseD1Ev=0x08c56358 _ZN24CHBMOSTControlClientBaseD0Ev=0x08c563d8 _ZThn16_N24CHBMOSTControlClientBaseD1Ev=0x08c5634c _ZThn16_N24CHBMOSTControlClientBaseD0Ev=0x08c563cc _ZThn16_N24CHBMOSTControlClientBase7notify1Ev=0x08c56550 _ZThn16_N24CHBMOSTControlClientBase7notify2Ev=0x08c5656c _ZTV24CHBMOSTControlClientBase=0x098014dc _ZN18CHBClient_08088cd0C2Ev=0x08088cd0 _ZN18CHBClient_08088cd0D2Ev=0x08088cf4 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CHBMOSTControlClientBase.h"

extern const char sourceFile[] __asm__("s_09801534");

CHBMOSTControlClientBase::CHBMOSTControlClientBase(void *context)
{
    m_broker = 0;
    m_sequence = 0;
    m_broker = CHBMOSTControlClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CHBMOSTControlClientBase::~CHBMOSTControlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CHBMOSTControlClientBase::request(int id, bool start)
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

void CHBMOSTControlClientBase::onAvailability(const int &, const int &) { hbNotSupported(); }
void CHBMOSTControlClientBase::onConnectionState(const int &, const int &) { hbNotSupported(); }
void CHBMOSTControlClientBase::onRequest0(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::onRequest1(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::onRequest2(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::onResult0(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::onResult1(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::onResult2(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::onError(int) { hbNotSupported(); }
void CHBMOSTControlClientBase::notify1() {}
void CHBMOSTControlClientBase::notify2() {}
