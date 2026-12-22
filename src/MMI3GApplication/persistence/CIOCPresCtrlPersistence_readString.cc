/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadString __asm__("d_09d03b68");
extern const char textSparePartNumber[] __asm__("s_096c6198");
extern const char textSerialNumber[] __asm__("s_096c61b0");
extern const char textSystemName[] __asm__("s_096c61c8");
extern const char textCurrentVersion[] __asm__("s_096c61dc");
extern const char textTrainName[] __asm__("s_096c61f8");
extern const char textWrongKey[] __asm__("s_096c6210");
extern const char textInvalidKey[] __asm__("s_096c6250");
extern const char textStartTimer[] __asm__("s_096c5da8");
extern const char textTrue[] __asm__("s_096c5dc0");
extern const char textFalse[] __asm__("s_096c5dc8");
extern const char textBusy[] __asm__("s_096c625c");

void CIOCPresCtrlPersistence::processReadString(const long long &key, int queued)
{
    CHBTrace trace(&traceReadString);
    int id;
    switch (key) {
    case 0x110006:
        trace.info(textSparePartNumber);
        id = 6;
        break;
    case 0x11000a:
        trace.info(textSerialNumber);
        id = 10;
        break;
    case 0x11000c:
        trace.info(textSystemName);
        id = 3;
        break;
    case 0x120001:
        trace.info(textCurrentVersion);
        id = 34;
        break;
    case 0x120004:
        trace.info(textTrainName);
        id = 37;
        break;
    default:
        trace.error(textWrongKey);
        CHBString text(textInvalidKey);
        m_stub->responseReadString(3, key, text, 2);
        finishRequest(queued);
        return;
    }
    if ((!isBusy() || queued) && isConnected()) {
        m_key = key;
        m_id = id;
        m_operation = READ_STRING;
        m_busy = 1;
        trace.info(textStartTimer);
        startTimer(RESPONSE_TIMER, 60000);
        CDiagBusData data;
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(1);
    } else {
        if (!m_connected && !m_startup->isConnected())
            startTimer(CONNECT_TIMER, 10000);
        trace.warning(textBusy, m_busy ? textTrue : textFalse, queued ? textTrue : textFalse,
                      m_connected ? textTrue : textFalse, key, id);
        SIOCRequest request;
        request.m_key = key;
        request.m_id = id;
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}
