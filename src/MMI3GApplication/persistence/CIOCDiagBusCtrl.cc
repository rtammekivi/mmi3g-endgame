/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDiagBusDataC1ERKS_=0x0807d454 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceRequest __asm__("d_09d030d4");
extern const CHBTraceInfo traceStatus __asm__("d_09d030a4");
extern const char textRequest[] __asm__("s_096b5630");
extern const char textByte[] __asm__("s_096b565c");
extern const char textNotSent[] __asm__("s_096b5670");
extern const char textKey[] __asm__("s_096b56e4");
extern const char textUnknownFunction[] __asm__("s_096b56fc");

void CIOCDiagBusCtrl::requestIocDiagBus(const int &key, const CDiagBusData &data)
{
    CHBTrace trace(&traceRequest);
    trace.info(textRequest, key);
    if (trace.isEnabled(8)) {
        const unsigned char *bytes = data.data();
        for (unsigned char i = 0; i < data.size() && i < 20; i++)
            trace.info(textByte, i, bytes[i]);
    }
    if (m_connected == 0 || data.size() > 4092) {
        trace.warning(textNotSent, data.size());
        return;
    }
    m_device->access()->setKey(key);
    m_device->access()->setData(data);
    m_device->access()->send(0);
}

void CIOCDiagBusCtrl::processStatus(const CHBLogDevInfoEvent *event)
{
    CHBTrace trace(&traceStatus);
    if (event->function() == 0xd13) {
        int key = m_device->access()->key().value();
        trace.info(textKey, key);
        CDiagBusData data = (m_device->access()->data().value());
        if (trace.isEnabled(8)) {
            const unsigned char *bytes = data.data();
            for (unsigned char i = 0; i < data.size() && i < 20; i++)
                trace.info(textByte, i, bytes[i]);
        }
        m_client->responseIocDiagBus(key, data);
    } else {
        trace.warning(textUnknownFunction, event->function());
    }
}
