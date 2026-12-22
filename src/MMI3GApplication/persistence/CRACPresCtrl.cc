/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadInt __asm__("d_09d02fd8");
extern const CHBTraceInfo traceReadBuffer __asm__("d_09d02fc0");
extern const CHBTraceInfo traceWriteInt __asm__("d_09d02fe4");
extern const char textReadInt[] __asm__("s_096b2b20");
extern const char textSavedDevice[] __asm__("s_096b2b40");
extern const char textInvalidKey[] __asm__("s_096b2b8c");
extern const char textNoReadBuffer[] __asm__("s_096b2f78");
extern const char textWriteInt[] __asm__("s_096b30f8");
extern const char textSetNotification[] __asm__("s_096b312c");
extern const char textResetDevice[] __asm__("s_096b317c");
extern const char textNewDevice[] __asm__("s_096b31d4");
extern const char textNoWriteInt[] __asm__("s_096b3228");

void CRACPresCtrl::requestReadInt(const long long &key)
{
    CHBTrace trace(&traceReadInt);
    trace.info(textReadInt);
    if (key == 1) {
        trace.info(textSavedDevice, m_deviceId);
        m_stub->responseReadInt(6, key, m_deviceId, 0);
    } else {
        trace.warning(textInvalidKey);
        m_stub->responseReadInt(6, key, -1, 2);
    }
}

void CRACPresCtrl::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&traceReadBuffer);
    trace.warning(textNoReadBuffer);
    CPersistenceData data;
    m_stub->responseReadBuffer(6, key, data, m_status);
}

void CRACPresCtrl::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&traceWriteInt);
    trace.info(textWriteInt, key, value);
    switch (key) {
    case 1: {
        trace.info(textSetNotification);
        m_status = 0;
        if (m_deviceId) {
            trace.info(textResetDevice, m_deviceId);
            if (!setNotification(m_deviceId, 0x200, 2))
                m_status = 4;
        }
        if (value > 0) {
            trace.info(textNewDevice, value);
            if (!setNotification(value, 0x200, 1))
                m_status = 4;
        }
        m_deviceId = value;
        m_stub->responseWriteInt(6, key, m_status);
        break;
    }
    default:
        trace.warning(textNoWriteInt);
        m_stub->responseWriteInt(6, key, 2);
    }
}
