/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN18CHBClient_0871a370C2Ev=0x0871a370 _ZTV21TDiagPersistenceAgent=0x0969f748 _ZN21TDiagPersistenceAgentC1EP18CDiagHMIMethodImplMS0_FvRK20SPersistenceResponseE=0x088c86d8 */
#include "CDiagHMIMethodImpl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d01384");

TDiagPersistenceAgent::TDiagPersistenceAgent(CDiagHMIMethodImpl *owner, Callback callback)
    : m_owner(owner), m_callback(callback), m_broker(0), m_readInt(0), m_writeInt(0), m_readData(0), m_writeData(0),
      m_writeString(0), m_readString(0)
{
    CHBTrace trace(&traceConstructor);
    m_broker = CSPHPersistenceClientBaseBroker::attach(persistenceName);
    if (!m_broker)
        hbAssertFailed(322, fileName);
}

TDiagPersistenceAgent *TDiagPersistenceAgent::create(CDiagHMIMethodImpl *owner, Callback callback)
{
    return new TDiagPersistenceAgent(owner, callback);
}

void TDiagPersistenceAgent::writeData(const long long &nameSpace, const long long &key, const CSPHPersistenceData &data)
{
    notify(m_writeData, 0x80000002);
    m_broker->requestWriteData(nameSpace, key, data);
}

void TDiagPersistenceAgent::readData(const long long &nameSpace, const long long &key)
{
    notify(m_readData, 0x80000003);
    m_broker->requestReadData(nameSpace, key);
}

void TDiagPersistenceAgent::readInt(const long long &nameSpace, const long long &key)
{
    notify(m_readInt, 0x80000001);
    m_broker->requestReadInt(nameSpace, key);
}
