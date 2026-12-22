/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN25CSPHPersistenceClientBaseC2EPv=0x08718948 _ZN25CSPHPersistenceClientBaseD2Ev=0x087189b4 _ZN25CSPHPersistenceClientBaseD1Ev=0x08718a34 _ZN25CSPHPersistenceClientBaseD0Ev=0x08718ab4 _ZThn16_N25CSPHPersistenceClientBaseD1Ev=0x08718a28 _ZThn16_N25CSPHPersistenceClientBaseD0Ev=0x08718aa8 _ZThn16_N25CSPHPersistenceClientBase7notify1Ev=0x08718e0c _ZThn16_N25CSPHPersistenceClientBase7notify2Ev=0x08718e28 _ZTV25CSPHPersistenceClientBase=0x095d8128 _ZN18CHBClient_0871a370C2Ev=0x0871a370 _ZN18CHBClient_0871a370D2Ev=0x0871a394 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPHPersistenceClientBase.h"

extern const char sourceFile[] __asm__("s_095d81e0");

CSPHPersistenceClientBase::CSPHPersistenceClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPHPersistenceClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPHPersistenceClientBase::~CSPHPersistenceClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPHPersistenceClientBase::request(int id, bool start)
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

int CSPHPersistenceClientBase::vf3() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf4() { return hbNotSupported(); }
void CSPHPersistenceClientBase::responseWriteInt(int, long long, const int &) { hbNotSupported(); }
int CSPHPersistenceClientBase::vf6() { return hbNotSupported(); }
void CSPHPersistenceClientBase::responseReadInt(int, long long, int, const int &) { hbNotSupported(); }
int CSPHPersistenceClientBase::vf8() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf9() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf10() { return hbNotSupported(); }
void CSPHPersistenceClientBase::responseReadArray(int device, long long key, const CByteList &value, const int &error) { hbNotSupported(); }
int CSPHPersistenceClientBase::vf12() { return hbNotSupported(); }
void CSPHPersistenceClientBase::responseWriteString(int, long long, const int &) { hbNotSupported(); }
int CSPHPersistenceClientBase::vf14() { return hbNotSupported(); }
void CSPHPersistenceClientBase::responseReadString(int device, long long key, const CHBString &value, const int &error) { hbNotSupported(); }
int CSPHPersistenceClientBase::vf16() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf17() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf18() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf19() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf20() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf21() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf22() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf23() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf24() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf25() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf26() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf27() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf28() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf29() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf30() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf31() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf32() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf33() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf34() { return hbNotSupported(); }
int CSPHPersistenceClientBase::vf35() { return hbNotSupported(); }
void CSPHPersistenceClientBase::notify1() {}
void CSPHPersistenceClientBase::notify2() {}
