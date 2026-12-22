/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayC1ERKS_=0x0831b288 _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceExternal __asm__("d_09d02e70");
extern const char textNoBroker[] __asm__("s_096b187c");
extern const char textBusy[] __asm__("s_096b18c4");
extern const char textRequestError[] __asm__("s_096b1918");
extern const char textInvalid[] __asm__("s_096b196c");
extern const char textOk[] __asm__("s_096b19bc");
extern const char textWritten[] __asm__("s_096b1a2c");
extern const char textInt[] __asm__("s_096b1a88");
extern const char textBuffer[] __asm__("s_096b1ad4");
extern const char textEntry[] __asm__("s_096b1b24");
extern const char textArray[] __asm__("s_096b1b68");
extern const char textString[] __asm__("s_096b1bb4");
extern const char textLanguages[] __asm__("s_096b1c04");
extern const char textUnknown[] __asm__("s_096b1c60");

void CPersistenceNotificationConsumer::processEventExternal(const CPersistenceNotification *event)
{
    CHBTrace trace(&traceExternal);
    const CSPHPersistenceClientBaseBroker *broker = event->m_broker;
    if (broker == 0) {
        trace.info(textNoBroker);
        return;
    }
    int result = event->m_result;
    unsigned id = event->m_id;
    int error = broker->result();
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
            trace.debug(textOk, id, broker->nameSpace(), broker->key(), error);
        switch (id) {
        case 0x80000000:
        case 0x80000002:
        case 0x80000004:
        case 0x80000006:
            trace.info(textWritten);
            break;
        case 0x80000001:
            if (trace.isEnabled(64))
                trace.debug(textInt, broker->intValue());
            break;
        case 0x80000003: {
            trace.info(textBuffer);
            CPersistenceData data(broker->data());
            for (int i = 0; i < data.size(); i++)
                trace.info(textEntry, i, data.at(i));
            break;
        }
        case 0x80000007: {
            trace.info(textArray);
            CPersistenceIntArray data(broker->array());
            for (int i = 0; i < data.size(); i++)
                trace.info(textEntry, i, data.at(i));
            break;
        }
        case 0x80000005: {
            CHBString text(broker->string());
            if (trace.isEnabled(64))
                trace.debug(textString, text.text());
            break;
        }
        case 0x8000000c: {
            const CHBString &languages = broker->languages();
            if (trace.isEnabled(64))
                trace.debug(textLanguages, languages.text());
            break;
        }
        }
        break;
    default:
        trace.info(textUnknown, id);
        break;
    }
}
