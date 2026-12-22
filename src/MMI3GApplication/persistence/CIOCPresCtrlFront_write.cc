/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceWriteInt __asm__("d_09d036f4");
extern const char textEjectLock[] __asm__("s_096bf694");
extern const char textEjectLockPersistent[] __asm__("s_096bf6b4");
extern const char textWrongInt[] __asm__("s_096bf5e0");
extern const char textSend[] __asm__("s_096bf4b8");
extern const char textTimer[] __asm__("s_096bf4d0");
extern const char textBusy[] __asm__("s_096bf4dc");

void CIOCPresCtrlFront::processWriteInt(const long long &key, int value, int queued)
{
    CHBTrace trace(&traceWriteInt);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x500000: {
        char byte = value;
        trace.info(textEjectLock, value);
        id = 13;
        data.stream().write(&byte, 1);
        break;
    }
    case 0x500001: {
        char byte = value;
        trace.info(textEjectLockPersistent, value);
        id = 14;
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
