/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPSmsForBthsClientBaseC2EPv=0x0895d1e4 _ZN23CSPSmsForBthsClientBaseD2Ev=0x0895d250 _ZN23CSPSmsForBthsClientBaseD1Ev=0x0895d2d0 _ZN23CSPSmsForBthsClientBaseD0Ev=0x0895d350 _ZThn16_N23CSPSmsForBthsClientBaseD1Ev=0x0895d2c4 _ZThn16_N23CSPSmsForBthsClientBaseD0Ev=0x0895d344 _ZThn16_N23CSPSmsForBthsClientBase7notify1Ev=0x0895d4f0 _ZThn16_N23CSPSmsForBthsClientBase7notify2Ev=0x0895d50c _ZTV23CSPSmsForBthsClientBase=0x096ea9b8 _ZN18CHBClient_0895e250C2Ev=0x0895e250 _ZN18CHBClient_0895e250D2Ev=0x0895e274 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSmsForBthsClientBase.h"

extern const char sourceFile[] __asm__("s_096eaa18");

CSPSmsForBthsClientBase::CSPSmsForBthsClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPSmsForBthsClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSmsForBthsClientBase::~CSPSmsForBthsClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPSmsForBthsClientBase::request(int id, bool start)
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

void CSPSmsForBthsClientBase::smsServiceChanged(const int &available, const int &state) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf4(int id) { hbNotSupported(); }
void CSPSmsForBthsClientBase::responseMessageSent(const int &error, const int &reference) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf6(int id) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf7(const int &error) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf8(int id) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf9(const int &error) { hbNotSupported(); }
void CSPSmsForBthsClientBase::entryChanged(const int &change, const int &storage, const int &index, const int &status, const CHBString &data, const CHBString &name) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf11(int id) { hbNotSupported(); }
void CSPSmsForBthsClientBase::responseList(const int &error, const CSmsItemList &items) { hbNotSupported(); }
void CSPSmsForBthsClientBase::vf13(int code) { hbNotSupported(); }
void CSPSmsForBthsClientBase::notify1() {}
void CSPSmsForBthsClientBase::notify2() {}
