/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceConnected __asm__("d_09d03b50");
extern const char textConnected[] __asm__("s_096c715c");
extern const CHBTraceInfo traceAnyError __asm__("d_09d03b2c");
extern const char textDeviceList[] __asm__("s_096c81a8");
extern const char textExtDeviceList[] __asm__("s_096c81e4");
extern const char textFunctionList[] __asm__("s_096c8224");
extern const char textProtocolSwitch[] __asm__("s_096c8264");
extern const char textTelSettings[] __asm__("s_096c82a8");
extern const char textPersistencyError[] __asm__("s_096c82e8");
extern const char textUnknownFunction[] __asm__("s_096c8304");

void CIOCPresCtrlPersistence::processConnected()
{
    CHBTrace trace(&traceConnected);
    trace.warning(textConnected);
    m_device->access()->attach(this);
    m_connected = 1;
    m_deviceListMask[REQUESTED] = 0;
    m_deviceListMask[CONFIRMED] = 0;
    m_extDeviceListMask[REQUESTED] = 0;
    m_extDeviceListMask[CONFIRMED] = 0;
    m_functionListMask[REQUESTED] = 0;
    m_functionListMask[CONFIRMED] = 0;
    m_protocolSwitchMask[REQUESTED] = 0;
    m_protocolSwitchMask[CONFIRMED] = 0;
    m_telRequests[0] = 0;
    m_telRequests[1] = 0;
    m_telRequests[2] = 0;
    for (unsigned char i = 0; i < READ_COUNT; ++i)
        m_pendingReads[i] = 0;
    stopTimer(CONNECT_TIMER);
    CIOCPresCtrlPersistence::processNextQueueElem();
}

void CIOCPresCtrlPersistence::processAnyError(const CHBLogDevInfoEvent *event)
{
    CHBTrace trace(&traceAnyError);
    if (m_key >= 0x100010 && m_key <= 0x10002f) {
        trace.warning(textDeviceList);
        m_deviceListMask[REQUESTED] = 0;
        m_pendingReads[DEVICE_LIST] = 0;
    } else if (m_key >= 0x100030 && m_key <= 0x100036) {
        trace.warning(textExtDeviceList);
        m_extDeviceListMask[REQUESTED] = 0;
        m_pendingReads[EXT_DEVICE_LIST] = 0;
    } else if (m_key >= 0x100040 && m_key <= 0x100046) {
        trace.warning(textFunctionList);
        m_functionListMask[REQUESTED] = 0;
        m_pendingReads[FUNCTION_LIST] = 0;
    } else if (m_key >= 0x100050 && m_key <= 0x10005e) {
        trace.warning(textProtocolSwitch);
        m_protocolSwitchMask[REQUESTED] = 0;
        m_pendingReads[PROTOCOL_SWITCH] = 0;
    } else if (m_key >= 0x14002c && m_key <= 0x14002e) {
        trace.warning(textTelSettings);
        m_pendingReads[TEL_SETTINGS] = 0;
    }
    int error = m_device->access()->error() == 64 ? 9 : 5;
    if (event->function() == 0xd08) {
        trace.warning(textPersistencyError);
        processResponse(event, error);
        CIOCPresCtrlPersistence::processNextQueueElem();
    } else if (trace.isEnabled(64)) {
        trace.debug(textUnknownFunction, event->function());
    }
}
