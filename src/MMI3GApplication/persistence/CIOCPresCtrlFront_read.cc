/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadString __asm__("d_09d036d0");
extern const CHBTraceInfo traceReadBuffer __asm__("d_09d036dc");
extern const CHBTraceInfo traceReadInt __asm__("d_09d036e8");
extern const char textWrongString[] __asm__("s_096bf480");
extern const char textWrongBuffer[] __asm__("s_096bf514");
extern const char textWrongInt[] __asm__("s_096bf5e0");
extern const char textEjectLock[] __asm__("s_096bf57c");
extern const char textFrontAvailable[] __asm__("s_096bf590");
extern const char textFrequencyRange[] __asm__("s_096bf5ac");
extern const char textWakeupReason[] __asm__("s_096bf5cc");
extern const char textSend[] __asm__("s_096bf4b8");
extern const char textTimer[] __asm__("s_096bf4d0");
extern const char textBusy[] __asm__("s_096bf4dc");

void CIOCPresCtrlFront::processReadString(const long long &key, int queued)
{
    CHBTrace trace(&traceReadString);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x500009:
        id = 6;
        break;
    default:
        trace.warning(textWrongString, key);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        trace.info(textSend, id);
        m_key = key;
        m_operation = READ_STRING;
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

void CIOCPresCtrlFront::processReadBuffer(const long long &key, int queued)
{
    CHBTrace trace(&traceReadBuffer);
    SIOCRequest request;
    CDiagBusData data;
    int id;
    switch (key) {
    case 0x500004:
        id = 7;
        break;
    case 0x500005:
        id = 8;
        break;
    case 0x500006:
        id = 63;
        break;
    case 0x500007:
        id = 69;
        break;
    case 0x500008:
        id = 15;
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

void CIOCPresCtrlFront::processReadInt(const long long &key, int queued)
{
    CHBTrace trace(&traceReadInt);
    SIOCRequest request;
    int id;
    switch (key) {
    case 0x500000:
        trace.info(textEjectLock);
        id = 12;
        break;
    case 0x500002:
        trace.info(textFrontAvailable);
        id = 1;
        break;
    case 0x500003:
        trace.info(textFrequencyRange);
        id = 62;
        break;
    case 0x50000a:
        trace.info(textWakeupReason);
        id = 2;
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
        CDiagBusData data;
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
