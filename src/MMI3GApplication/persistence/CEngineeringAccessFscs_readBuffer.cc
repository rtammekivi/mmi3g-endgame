/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN20CPersistenceIntArrayC1ERKS_=0x0831b288 _ZN20CPersistenceIntArrayD1Ev=0x080728e0 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiFscsReadBuffer __asm__("d_09d042dc");
extern const char sReadBuffer[] __asm__("s_096cfc6c");
extern const char sNotAvailable[] __asm__("s_096cfca8");
extern const char sAvailable[] __asm__("s_096cfd14");
extern const char sInvalidKey[] __asm__("s_096cfd6c");

static inline void assign(int &to, const int &from)
{
    to = from;
}

void CEngineeringAccessFscs::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiFscsReadBuffer);
    trace.info(sReadBuffer, key);
    CPersistenceData data;
    m_result = 4;
    switch (key) {
    case 0x1c0000: {
        CFscsClient *client = m_client;
        assign(m_status, client->m_installedStatus);
        CPersistenceIntArray entries(client->m_installed);
        if (m_status == 2) {
            convert(entries, data);
            m_result = 0;
        }
        break;
    }
    case 0x1c0001: {
        CFscsClient *client = m_client;
        assign(m_status, client->m_rejectedStatus);
        CPersistenceIntArray entries(client->m_rejected);
        if (m_status == 2) {
            convert(entries, data);
            m_result = 0;
        }
        break;
    }
    case 0x1c0005:
        m_client->requestKey(this);
        return;
    default:
        data = CPersistenceData(-1);
        m_result = 2;
        break;
    }
    switch (m_result) {
    case 4:
        trace.info(sNotAvailable, key);
        break;
    case 0:
        trace.info(sAvailable, key);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    m_stub->responseReadBuffer(1, key, data, m_result);
}
