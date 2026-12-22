/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CPersistencePresCtrl.h"

extern const char dtcSourceFile[] __asm__("s_096b8e30");

void CSGErrorMemoryClient::requestStatusControl(const CErrorMemoryIds &ids, int type, int mode,
                                                const int &enabled, const CHBString &client, int count)
{
    if (m_broker == 0)
        hbAssertFailed(371, dtcSourceFile);
    else
        m_broker->requestStatusControl(ids, type, mode, enabled, client, count);
}

void CSGErrorMemoryClient::requestClear(const CErrorMemoryIds &ids, int type, int mode,
                                                const int &enabled, const CHBString &client, int count)
{
    if (m_broker == 0)
        hbAssertFailed(382, dtcSourceFile);
    else
        m_broker->requestClear(ids, type, mode, enabled, client, count);
}

int CSGErrorMemoryClient::requestDtc(int id, int type, int mode, const int &status,
                                     const CErrorMemoryFilter &filter, int count)
{
    if (m_broker)
        return m_broker->requestDtc(this, id, type, mode, status, filter, count);
    hbAssertFailed(393, dtcSourceFile);
    return 0;
}

int CSGErrorMemoryClient::requestList(int id, const int &enabled, const CErrorMemoryFilter &filter, int count)
{
    if (m_broker)
        return m_broker->requestList(this, id, enabled, filter, count);
    hbAssertFailed(409, dtcSourceFile);
    return 0;
}
