/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceWriteString __asm__("d_09d037fc");
extern const char textSpeedMin[] __asm__("s_096c0704");
extern const char textSpeedMax[] __asm__("s_096c070c");
extern const char textWrongString[] __asm__("s_096c0718");
extern const char textSend[] __asm__("s_096c061c");
extern const char textTimer[] __asm__("s_096c0634");
extern const char textBusy[] __asm__("s_096c0640");

void CIOCPresCtrlGW::processWriteString(const long long &key, int queued)
{
    CHBTrace trace(&traceWriteString);
    SIOCRequest request;
    CDiagBusData data;
    const int id = 25;
    switch (key) {
    case 0x400000: {
        char speed = 0;
        trace.info(textSpeedMin);
        data.stream().write(&speed, 1);
        break;
    }
    case 0x400001: {
        char speed = 0xff;
        trace.info(textSpeedMax);
        data.stream().write(&speed, 1);
        break;
    }
    default:
        trace.warning(textWrongString, key);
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
        request.m_type = WRITE_REQUEST;
        enqueue(request);
    }
}
