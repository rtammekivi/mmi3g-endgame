/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN24CHBSyncRoutingClientBaseC2EPv=0x08de6ba4 _ZN24CHBSyncRoutingClientBaseD2Ev=0x08de6c10 _ZN24CHBSyncRoutingClientBaseD1Ev=0x08de6c90 _ZN24CHBSyncRoutingClientBaseD0Ev=0x08de6d10 _ZThn16_N24CHBSyncRoutingClientBaseD1Ev=0x08de6c84 _ZThn16_N24CHBSyncRoutingClientBaseD0Ev=0x08de6d04 _ZThn16_N24CHBSyncRoutingClientBase7notify1Ev=0x08de6eb0 _ZThn16_N24CHBSyncRoutingClientBase7notify2Ev=0x08de6ecc _ZTV24CHBSyncRoutingClientBase=0x09858d3c _ZN18CHBClient_08de84b8C2Ev=0x08de84b8 _ZN18CHBClient_08de84b8D2Ev=0x08de84dc _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CHBSyncRoutingClientBase.h"

extern const char sourceFile[] __asm__("s_09858d9c");

CHBSyncRoutingClientBase::CHBSyncRoutingClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CHBSyncRoutingClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CHBSyncRoutingClientBase::~CHBSyncRoutingClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CHBSyncRoutingClientBase::request(int id, bool start)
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

void CHBSyncRoutingClientBase::availableChannelsChanged(const unsigned char &, const int &)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::boundaryChanged(const unsigned char &, const int &)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::requestInitResourceFailed(int)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::requestDeinitResourceFailed(int)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::requestAllocationTableFailed(int)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::requestChannelCountFailed(int)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::responseInitResource(const CHBString &, const CHBString &, const int &, const CHBStream &, const CHBStream &)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::responseDeinitResource(const CHBString &, const int &, const CHBStream &)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::responseAllocationTable(unsigned char, const CHBStream &)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::responseChannelCount(unsigned char)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::responseFailed(int)
{
    hbNotSupported();
}

void CHBSyncRoutingClientBase::notify1() {}
void CHBSyncRoutingClientBase::notify2() {}
