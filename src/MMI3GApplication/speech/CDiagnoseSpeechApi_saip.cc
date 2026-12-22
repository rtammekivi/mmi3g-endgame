/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CSpeechStringListC1Ei=0x0806c468 _ZN17CSpeechStringListC1ERKS_=0x0806c508 _ZN17CSpeechStringListD1Ev=0x0804d4b0 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiSaipEvent __asm__("d_09ce2f50");

extern const char sCDiagnoseSpeechApiOnSaipEventWasCalled[] __asm__("s_095a24ac");
extern const char sCDiagnoseSpeechApiOnSaipEventNoCallbackObjec[] __asm__("s_095a24dc");
extern const char sEventTrigger[] __asm__("s_095a136c");
extern const char sSAIPPREMODESWITCH[] __asm__("s_095a137c");
extern const char sCDiagnoseSpeechApiOnSaipEventErrorReadingEve[] __asm__("s_095a2524");
extern const char sEventParams[] __asm__("s_095a13a8");
extern const char sCDiagnoseSpeechApiOnSaipEventErrorReadingEve2[] __asm__("s_095a2580");
extern const char sCDiagnoseSpeechApiOnSaipEventParseSAIPEVENT[] __asm__("s_095a25c0");
extern const char sCDiagnoseSpeechApiOnSaipEventNULLPOINTER[] __asm__("s_095a25f4");
extern const char sSpace[] __asm__("s_095a2628");
extern const char sCDiagnoseSpeechApiOnSaipEventStoreClippingCo[] __asm__("s_095a262c");

int findString(CSssField *event, const char *name, const char **value) __asm__("FUN_0804beb0");
int compareName(const char *a, const char *b) __asm__("FUN_0804b60c");
int findField(int fields, const char *name, CSssField **field) __asm__("FUN_0804a3c8");
int fieldCount(CSssField *field, int *count) __asm__("FUN_0804d27c");

int CDiagnoseSpeechApi::onSaipEvent(CDiagnoseSpeechListener *listener, CSssField *event)
{
    int result = 0;
    const char *trigger = 0;
    CSssField *params = 0;
    int count = 0;
    CHBString text;
    CSpeechStringList counters(0);
    CHBTrace trace(&tiSaipEvent);
    trace.info(sCDiagnoseSpeechApiOnSaipEventWasCalled);
    if ((!listener || !event) != 0) {
        trace.info(sCDiagnoseSpeechApiOnSaipEventNoCallbackObjec);
    } else if (findString(event, sEventTrigger, &trigger) || compareName(trigger, sSAIPPREMODESWITCH)) {
        trace.info(sCDiagnoseSpeechApiOnSaipEventErrorReadingEve);
    } else {
        result = findField(event->m_params, sEventParams, &params);
        if (result) {
            trace.info(sCDiagnoseSpeechApiOnSaipEventErrorReadingEve2, result);
        } else if (params) {
            trace.info(sCDiagnoseSpeechApiOnSaipEventParseSAIPEVENT);
            fieldCount(params, &count);
            if (params->m_type == 5 && count && params->m_child->m_type != 2) {
                CSssField *field = params->m_child->m_child;
                if (!field) {
                    trace.error(sCDiagnoseSpeechApiOnSaipEventNULLPOINTER);
                } else {
                    text = CHBString(field->m_text);
                    field = field->m_next;
                    if (!field) {
                        trace.error(sCDiagnoseSpeechApiOnSaipEventNULLPOINTER);
                    } else {
                        text = CHBString(field->m_text);
                        CHBStringIterator it = text.begin();
                        CHBString separator(sSpace);
                        CHBString counter;
                        do {
                            it = text.find(separator, text.begin());
                            counter = text.left(it);
                            counters.append(counter);
                            it.advance(it, 1);
                            text = text.mid(it);
                        } while (text.begin() != text.end());
                        if (!listener->storeClippingCounter(counters))
                            trace.error(sCDiagnoseSpeechApiOnSaipEventStoreClippingCo);
                    }
                }
            }
        }
    }
    return 1;
}
