/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d037d8");
extern const CHBTraceInfo traceReadInt __asm__("d_09d037f0");
extern const char textWrongBuffer[] __asm__("s_096c05e4");
extern const char textWrongInt[] __asm__("s_096c0674");
extern const char textSend[] __asm__("s_096c061c");
extern const char textTimer[] __asm__("s_096c0634");
extern const char textBusy[] __asm__("s_096c0640");

void CIOCPresCtrlGW::processReadBuffer(const long long &key, int queued)
{
    CHBTrace trace(&traceReadBuffer);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x400004:
        id = 8;
        break;
    case 0x400005:
        id = 9;
        break;
    case 0x400006:
        id = 32;
        break;
    case 0x400007:
        id = 21;
        break;
    case 0x400008:
        id = 1008;
        break;
    default:
        trace.warning(textWrongBuffer, key);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_operation = READ_BUFFER;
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
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}

void CIOCPresCtrlGW::processReadInt(const long long &key, int queued)
{
    CHBTrace trace(&traceReadInt);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x400002:
        id = 1002;
        break;
    case 0x400003:
        id = 1003;
        break;
    default:
        trace.warning(textWrongInt, key);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_operation = READ_INT;
        m_busy = 1;
        trace.info(textTimer);
        startTimer(10000);
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(1);
    } else {
        trace.info(textBusy);
        request.m_key = key;
        request.m_id = id;
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}
