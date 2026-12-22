/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CErrorMemoryFilterC1Ev=0x08c7aa10 _ZN18CErrorMemoryFilterD1Ev=0x08c7aa60 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceWriteInt __asm__("d_09d03128");
extern const CHBTraceInfo traceGetDtc __asm__("d_09d030e0");
extern const char textUnknownDtc[] __asm__("s_096b8e44");
extern const char textSubDtc[] __asm__("s_096b8e64");
extern const char textBusy[] __asm__("s_096b8ec0");

void CDTCPresCtrl::writeInt(const long long &key, const int &value)
{
    CHBTrace trace(&traceWriteInt);
    m_status = 4;
    if (key == 0x10001) {
        if (unsigned(value) > 279) {
            trace.info(textUnknownDtc, key);
            m_status = 5;
        } else if (value > 80) {
            trace.info(textSubDtc);
            m_status = 5;
        } else {
            m_selectedDtc = value;
            m_status = 0;
        }
    } else {
        m_status = 2;
    }
    m_stub->responseWriteInt(2, key, m_status);
}

bool CDTCPresCtrl::getDtc(const int &id)
{
    CHBTrace trace(&traceGetDtc);
    if (m_pendingDtc != NO_DTC) {
        trace.info(textBusy);
        return false;
    }
    CErrorMemoryFilter filter;
    m_errorMemory.requestDtc(id, 0, 0, 0, filter, 1);
    return true;
}
