/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CErrorMemoryIdsC1Ev=0x08073e7c _ZN15CErrorMemoryIdsD1Ev=0x0804d504 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN18CErrorMemoryFilterC1Ev=0x08c7aa10 _ZN18CErrorMemoryFilterD1Ev=0x08c7aa60 */
#include "CPersistencePresCtrl.h"

extern const char clientName[] __asm__("s_096b8fc0");

void CDTCPresCtrl::requestWriteString(const long long &key, const CHBString &text)
{
    CPersistenceData data;
    m_status = 4;
    switch (key) {
    case 0x10006: {
        CErrorMemoryFilter filter;
        requestList(m_selectedDtc, 0, filter, 1);
        m_status = 0;
        break;
    }
    case 0x10007: {
        CErrorMemoryFilter filter;
        requestList(m_selectedDtc, 1, filter, 1);
        m_status = 0;
        break;
    }
    case 0x10008: {
        CErrorMemoryIds ids;
        ids.append(280);
        requestDelete(ids);
        m_status = 0;
        break;
    }
    default:
        m_status = 2;
        break;
    }
    m_stub->responseWriteString(2, key, m_status);
}

void CDTCPresCtrl::closeSession()
{
    CErrorMemoryIds ids;
    ids.append(280);
    requestClear(ids, 0, 0, 1, CHBString(clientName), 1);
    m_statusControl = 0;
}
