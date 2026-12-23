/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN32CHBNetBlockInformationClientBaseC2EPv=0x08de923c _ZN32CHBNetBlockInformationClientBaseD2Ev=0x08de92a8 _ZN32CHBNetBlockInformationClientBaseD1Ev=0x08de9328 _ZN32CHBNetBlockInformationClientBaseD0Ev=0x08de93a8 _ZThn16_N32CHBNetBlockInformationClientBaseD1Ev=0x08de931c _ZThn16_N32CHBNetBlockInformationClientBaseD0Ev=0x08de939c _ZThn16_N32CHBNetBlockInformationClientBase7notify1Ev=0x08de9534 _ZThn16_N32CHBNetBlockInformationClientBase7notify2Ev=0x08de9550 _ZTV32CHBNetBlockInformationClientBase=0x09858fd4 _ZN18CHBClient_08dea980C2Ev=0x08dea980 _ZN18CHBClient_08dea980D2Ev=0x08dea9a4 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CHBNetBlockInformationClientBase.h"

extern const char sourceFile[] __asm__("s_09859030");

CHBNetBlockInformationClientBase::CHBNetBlockInformationClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CHBNetBlockInformationClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CHBNetBlockInformationClientBase::~CHBNetBlockInformationClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CHBNetBlockInformationClientBase::request(int id, bool start)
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

void CHBNetBlockInformationClientBase::nodeCountChanged(const unsigned char &, const int &)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::networkStateChanged(const int &, const int &)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::ownAddressChanged(const CHBNodePositionAddress &, const int &)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::versionChanged(const CHBNetBlockVersion &, const int &)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::configurationChanged(const int &, const int &)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::requestInformationFailed(int)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::responseInformation(const int &, const unsigned short &, const unsigned char &, const int &, const CHBStream &)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::requestCancelFailed(int)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::requestNotificationFailed(int)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::responseFailed(int)
{
    hbNotSupported();
}

void CHBNetBlockInformationClientBase::notify1() {}
void CHBNetBlockInformationClientBase::notify2() {}
