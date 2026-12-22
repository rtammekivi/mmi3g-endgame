/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CErrorMemoryIdsC1Ev=0x08073e7c _ZN15CErrorMemoryIdsD1Ev=0x0804d504 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d03110");
extern const char clientName[] __asm__("s_096b8fc0");
extern const char textInvalidKey[] __asm__("s_096b8fd4");
extern const char textUnknownDtc[] __asm__("s_096b8e44");
extern const char textSubDtc[] __asm__("s_096b8e64");

void CDTCPresCtrl::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&traceReadBuffer);
    CPersistenceData data;
    m_status = 4;
    if (key > 0x10000) {
        switch (key) {
        case 0x10002:
            if (!getDtc(int(m_selectedDtc))) {
                m_status = 9;
                break;
            }
            m_pendingDtc = key;
            return;
        case 0x10003:
        case 0x10004:
            if (!getDtc(0)) {
                m_status = 9;
                break;
            }
            m_data.resize(0, 0);
            m_nextSubDtc = 1;
            m_pendingDtc = key;
            return;
        case 0x10005:
            if (m_statusControl != 1) {
                CErrorMemoryIds ids;
                ids.append(280);
                requestStatusControl(ids, 0, 0, 1, CHBString(clientName), 1);
                m_statusControl = 1;
            }
            for (int i = m_records.size() - 1; i >= 0; i--) {
                for (int j = 0; j < m_records.at(i).size(); j++)
                    data.append(m_records.at(i).at(j));
            }
            m_status = 0;
            break;
        default:
            trace.info(textInvalidKey, key);
            m_status = 2;
            break;
        }
    } else {
        if ((unsigned long long)key > 279) {
            trace.info(textUnknownDtc, key);
            m_status = 2;
        }
        if (key > 80) {
            trace.info(textSubDtc);
            m_status = 2;
        }
        if (!getDtc(int(m_pendingDtc))) {
            m_status = 9;
        } else {
            m_pendingDtc = key;
            return;
        }
    }
    m_stub->responseReadBuffer(2, key, data, m_status);
}
