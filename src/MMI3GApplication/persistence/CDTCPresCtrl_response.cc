/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN18CErrorMemoryFilterC1Ev=0x08c7aa10 _ZN18CErrorMemoryFilterD1Ev=0x08c7aa60 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceError __asm__("d_09d030f8");
extern const CHBTraceInfo traceDtc __asm__("d_09d03104");
extern const CHBTraceInfo traceStatus __asm__("d_09d030ec");
extern const char textBusy[] __asm__("s_096b8ef4");
extern const char textError[] __asm__("s_096b8f10");
extern const char textNoSuccess[] __asm__("s_096b8f44");
extern const char textUnknownPending[] __asm__("s_096b8f7c");

void CDTCPresCtrl::processError(int error)
{
    CHBTrace trace(&traceError);
    if (error == 0x205) {
        CPersistenceData data;
        trace.info(textBusy);
        m_stub->responseReadInt(2, m_pendingDtc, 0, 9);
        m_stub->responseReadBuffer(2, m_pendingDtc, data, 9);
        m_pendingDtc = NO_DTC;
        return;
    }
    trace.error(textError, error);
}

void CDTCPresCtrl::responseGetDtc(int result, const CErrorMemoryRecord &record)
{
    CHBTrace trace(&traceDtc);
    CPersistenceData data;
    const unsigned char *bytes = record.data();
    if (!result) {
        CPersistenceData empty;
        trace.error(textNoSuccess);
        m_stub->responseReadBuffer(2, m_pendingDtc, empty, 4);
        m_pendingDtc = NO_DTC;
        return;
    }
    switch (m_pendingDtc) {
    case 0x10002:
        formatDtc(bytes, data);
        m_stub->responseReadBuffer(2, m_pendingDtc, data, 0);
        m_pendingDtc = NO_DTC;
        break;
    case 0x10003:
    case 0x10004:
        if (m_nextSubDtc > 80) {
            m_stub->responseReadBuffer(2, m_pendingDtc, m_data, 0);
            m_pendingDtc = NO_DTC;
        } else {
            if (m_pendingDtc == 0x10003 && ((bytes[6] >> 5) & 1))
                formatDtc(bytes, m_data);
            if (m_pendingDtc == 0x10004 && ((bytes[6] >> 4) & 1))
                formatDtc(bytes, m_data);
            CErrorMemoryFilter filter;
            requestDtc(m_nextSubDtc++, 0, 0, 0, filter, 1);
        }
        break;
    default:
        if (m_pendingDtc <= 278) {
            formatDtc(bytes, data);
            m_stub->responseReadBuffer(2, m_pendingDtc, data, 0);
            m_pendingDtc = NO_DTC;
        } else {
            trace.warning(textUnknownPending, m_pendingDtc);
            m_pendingDtc = NO_DTC;
        }
        break;
    }
}

void CDTCPresCtrl::responseStatus(int result, const CErrorMemoryRecord &record, const int &type)
{
    CHBTrace trace(&traceStatus);
    CPersistenceData data;
    if (type == 1) {
        formatDtc(record.data(), data);
        m_records.append(data);
        if (m_records.size() > 20)
            m_records.remove(0, m_records.size() - 20);
    }
}
