/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiReadIntegrity __asm__("d_09ce2f20");
extern const CHBTraceInfo tiReadDialog __asm__("d_09ce2f14");

extern const char sReadIntegrityCalled[] __asm__("s_095a0cc4");
extern const char sReadIntegrityNoCallback[] __asm__("s_095a0d00");
extern const char sVersionList[] __asm__("s_095a0d50");
extern const char sReadIntegrityParseError[] __asm__("s_095a0d60");
extern const char sReadIntegrityCountError[] __asm__("s_095a0db0");
extern const char sReadIntegrityEmptyList[] __asm__("s_095a0e00");
extern const char sIdSys[] __asm__("s_095a0e40");

extern const char sReadDialogCalled[] __asm__("s_095a0e48");
extern const char sReadDialogNoCallback[] __asm__("s_095a0e84");
extern const char sDefVersionList[] __asm__("s_095a0ed0");
extern const char sReadDialogParseError[] __asm__("s_095a0ee4");
extern const char sReadDialogCountError[] __asm__("s_095a0f30");
extern const char sReadDialogEmptyList[] __asm__("s_095a0f7c");
extern const char sIdDialog[] __asm__("s_095a0fb8");

int findField(int fields, const char *name, CSssField **field) __asm__("FUN_0804a3c8");
int fieldCount(CSssField *field, int *count) __asm__("FUN_0804d27c");
int compareName(const char *a, const char *b) __asm__("FUN_0804b60c");

int CDiagnoseSpeechApi::onReadIntegrityVersion(CDiagnoseSpeechListener *listener, CSssField *event)
{
    int rc = 0;
    int result = 0;
    CSssField *list = 0;
    int count = 0;
    int size = 0;
    CHBTrace trace(&tiReadIntegrity);
    trace.info(sReadIntegrityCalled);
    if ((!listener || !event) != 0) {
        trace.info(sReadIntegrityNoCallback);
    } else {
        rc = findField(event->m_params, sVersionList, &list);
        if (rc) {
            trace.error(sReadIntegrityParseError);
            return 0;
        }
        rc = fieldCount(list, &count);
        if (rc) {
            trace.error(sReadIntegrityCountError);
            return 0;
        }
        if (!count) {
            trace.error(sReadIntegrityEmptyList);
            return 0;
        }
        while (list && count--) {
            CSssField *item = list->m_child;
            fieldCount(item, &size);
            if (size) {
                item = item->m_child;
                if (item && item->m_type == 2 && item->m_text && compareName(item->m_text, sIdSys) == 0) {
                    if (item->m_next && item->m_next->m_type == 2) {
                        const char *text = item->m_next->m_text;
                        if (text)
                            result = listener->storeIntegrityVersion(text);
                    }
                }
            }
        }
    }
    return result;
}

int CDiagnoseSpeechApi::onReadDialogVersion(CDiagnoseSpeechListener *listener, CSssField *event)
{
    int rc = 0;
    int result = 0;
    CSssField *list = 0;
    int count = 0;
    int size = 0;
    CHBTrace trace(&tiReadDialog);
    trace.info(sReadDialogCalled);
    if ((!listener || !event) != 0) {
        trace.info(sReadDialogNoCallback);
    } else {
        rc = findField(event->m_params, sDefVersionList, &list);
        if (rc) {
            trace.error(sReadDialogParseError);
            return 0;
        }
        rc = fieldCount(list, &count);
        if (rc) {
            trace.error(sReadDialogCountError);
            return 0;
        }
        if (!count) {
            trace.error(sReadDialogEmptyList);
            return 0;
        }
        while (list && count--) {
            CSssField *item = list->m_child;
            fieldCount(item, &size);
            if (size) {
                item = item->m_child;
                if (item && item->m_type == 2 && item->m_text && compareName(item->m_text, sIdDialog) == 0) {
                    if (item->m_next && item->m_next->m_type == 2) {
                        const char *text = item->m_next->m_text;
                        if (text)
                            result = listener->storeDialogVersion(text);
                    }
                }
            }
        }
    }
    return result;
}
