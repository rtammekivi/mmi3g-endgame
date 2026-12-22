/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOControllerPresCtrl.h"

extern const CHBTraceInfo traceNotificationConsumer __asm__("d_09d0192c");
extern const char textNoBroker[] __asm__("s_096a5970");
extern const char textBusy[] __asm__("s_096a59b0");
extern const char textRequestError[] __asm__("s_096a59fc");
extern const char textInvalid[] __asm__("s_096a5a48");
extern const char textOk[] __asm__("s_096a5a90");
extern const char textByte[] __asm__("s_096a5b00");
extern const char textUnknown[] __asm__("s_096a5b38");

void CIOControllerNotificationConsumer::processEvent(const CIOControllerNotification *event)
{
    CHBTrace trace(&traceNotificationConsumer);
    const CIOControllerBroker *broker = event->m_broker;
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
    case 0x200: {
        if (trace.isEnabled(64))
            trace.debug(textOk, id, broker->domain(), broker->opType(), broker->id(), broker->error());
        CPersistenceData data(broker->data());
        for (int i = 0; i < data.size(); i++)
            trace.info(textByte, i, data.at(i));
        break;
    }
    default:
        trace.info(textUnknown, id);
        break;
    }
}
