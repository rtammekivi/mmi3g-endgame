/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceWriteInt __asm__("d_09d03904");
extern const char textSuspendMode[] __asm__("s_096c2130");
extern const char textSetDropDown[] __asm__("s_096c2164");
extern const char textStoreDropDown[] __asm__("s_096c2194");
extern const char textWrongInt[] __asm__("s_096c21c4");
extern const char textSend[] __asm__("s_096c2228");
extern const char textTimer[] __asm__("s_096c2268");
extern const char textBusy[] __asm__("s_096c229c");

void CIOCPresCtrlOnOff::processWriteInt(const long long &key, int value, int queued)
{
    CHBTrace trace(&traceWriteInt);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x300008: {
        char byte = value;
        trace.info(textSuspendMode, value);
        id = 814;
        data.stream().write(&byte, 1);
        break;
    }
    case 0x300009: {
        char byte = value;
        trace.info(textSetDropDown, value);
        id = 800;
        data.stream().write(&byte, 1);
        break;
    }
    case 0x30000a: {
        char byte = value;
        trace.info(textStoreDropDown, value);
        id = 804;
        data.stream().write(&byte, 1);
        break;
    }
    default:
        trace.warning(textWrongInt, key);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_operation = WRITE_VALUE;
        m_busy = 1;
        trace.info(textTimer);
        startTimer(10000);
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(0);
    } else {
        trace.info(textBusy);
        request.m_key = key;
        request.m_id = id;
        request.m_value = value;
        request.m_type = WRITE_REQUEST;
        enqueue(request);
    }
}
