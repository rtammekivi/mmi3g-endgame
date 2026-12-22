/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceInternal __asm__("d_09d02e64");
extern const char textNoBroker[] __asm__("s_096b15ec");
extern const char textBusy[] __asm__("s_096b1634");
extern const char textRequestError[] __asm__("s_096b1688");
extern const char textInvalid[] __asm__("s_096b16dc");
extern const char textOk[] __asm__("s_096b172c");
extern const char textResponse[] __asm__("s_096b177c");
extern const char textSize[] __asm__("s_096b17bc");
extern const char textByte[] __asm__("s_096b17dc");
extern const char textUnknown[] __asm__("s_096b17e8");

void CPersistenceNotificationConsumer::processEventInternal(const CIOCDiagBusNotification *event)
{
    CHBTrace trace(&traceInternal);
    const CIOCDiagBusBroker *broker = event->m_broker;
    if (broker == 0) {
        trace.info(textNoBroker);
        return;
    }
    int result = event->m_result;
    unsigned id = event->m_id;
    switch (result) {
    case 0x205:
        trace.info(textBusy, id);
        break;
    case 0x204:
        trace.info(textRequestError, id);
        break;
    case 0x201:
        trace.info(textInvalid, id);
        break;
    case 0x200:
        if (trace.isEnabled(64))
            trace.debug(textOk, id, broker->key());
        if (id == 0x80000000) {
            trace.info(textResponse);
            const CDiagBusData &data = broker->data();
            unsigned short size = data.size();
            trace.info(textSize, broker->key(), size);
            const unsigned char *bytes = data.data();
            for (unsigned short i = 0; int(i < size && i < 20); i++)
                trace.info(textByte, i, bytes[i]);
        }
        break;
    default:
        trace.info(textUnknown, id);
        break;
    }
}
