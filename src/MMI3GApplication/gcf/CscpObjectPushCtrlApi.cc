/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "CscpObjectPushCtrlApi.h"

extern const CHBTraceInfo traceObjectPushCtrlApi __asm__("d_09d8356c");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *block) __asm__("FUN_0807e3c4");
void *hbMemset(void *dst, int value, unsigned size) __asm__("FUN_0804b7cc");
unsigned hbStrlen(const char *s) __asm__("FUN_08048f00");
char *hbStrcpy(char *dst, const char *src) __asm__("FUN_08048cd0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sDataCtrlGetVCards[] __asm__("s_099e95b8");
extern const char sData[] __asm__("s_099e95cc");
extern const char sError[] __asm__("s_099e95d4");
extern const char sSendDataErrorNone[] __asm__("s_099e95dc");
extern const char sResult[] __asm__("s_099e95f4");
extern const char sDataCtrlOk[] __asm__("s_099e95fc");
extern const char sVcardName[] __asm__("s_099e960c");
extern const char sParseObjectPushListNoMemoryFoCObjectPushName[] __asm__("s_099e9618");
extern const char sDataCtrlSendData[] __asm__("s_099e9664");

void CscpObjectPushCtrlApi::mapGCFMessageToApi(CtemicscpapiListener *, const CHBString &, GCFStruct *gcf,
                                                CtemicscpCallback *)
{
    char **parsed = 0;
    unsigned count = 0;
    unsigned i = 0;
    CHBTrace trace(&traceObjectPushCtrlApi);
    if (gcf) {
        if (gcf->type == 2 && gcf->dest->name && StarRec_PAL_strcmp(gcf->dest->name, sDataCtrlGetVCards) == 0) {
            m_mutex.lock(-1);
            if (!m_vcards) {
                parsed = parseVCards(gcf, &count);
                if (!m_vcards) {
                    m_vcards = parsed;
                    m_count = count;
                } else {
                    for (; i < count; i++) {
                        if (parsed[i])
                            hbFree(parsed[i]);
                    }
                    hbFree(parsed);
                }
            }
            m_mutex.unlock();
        } else if (gcf->type == 2 && gcf->dest->name && StarRec_PAL_strcmp(gcf->dest->name, sData) == 0) {
            char *result = 0;
            if (GCFStruct_GetIdentifier(gcf, sError, &result) == 0)
                StarRec_PAL_strcmp(sSendDataErrorNone, result);
        }
    }
}

char **CscpObjectPushCtrlApi::parseVCards(GCFStruct *gcf, unsigned *count)
{
    char **vcards = 0;
    unsigned i = 0;
    CHBTrace trace(&traceObjectPushCtrlApi);
    GCFFV *names = 0;
    unsigned nameCount = 0;
    char *result = 0;
    int rc;
    if (((gcf == 0) | (count == 0)) != 0)
        return 0;
    rc = GCFStruct_GetIdentifier(gcf, sResult, &result);
    if (rc == 0) {
        if (StarRec_PAL_strcmp(sDataCtrlOk, result) != 0)
            return 0;
    } else {
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sVcardName, &names);
    if (rc)
        return 0;
    if (!names)
        return 0;
    if (GCFStruct_GetListLength(names, &nameCount))
        return 0;
    if (names->valueType != 5)
        return 0;
    *count = nameCount;
    vcards = (char **)hbMalloc(nameCount * sizeof(char *));
    if (!vcards)
        return 0;
    hbMemset(vcards, 0, *count * sizeof(char *));
    GCFFV *fv;
    for (fv = (GCFFV *)names->value; fv && i < nameCount; fv = fv->next, i++) {
        if (fv->valueType != 2) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (vcards[j])
                    hbFree(vcards[j]);
            }
            hbFree(vcards);
            return 0;
        }
        vcards[i] = (char *)hbMalloc(hbStrlen(fv->value) + 1);
        if (!vcards[i]) {
            unsigned j = 0;
            trace.error(sParseObjectPushListNoMemoryFoCObjectPushName);
            for (; j < nameCount; j++) {
                if (vcards[j])
                    hbFree(vcards[j]);
            }
            hbFree(vcards);
            return 0;
        }
        hbStrcpy(vcards[i], fv->value);
    }
    return vcards;
}

int CscpObjectPushCtrlApi::sendStringArray(const char **strings)
{
    int rc = 0;
    CHBString cmd(sDataCtrlSendData);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    int ok = 1;
    GCFFV *list = 0;
    CHBTrace trace(&traceObjectPushCtrlApi);
    if (!strings)
        return 0;
    if (gcf) {
        rc = GCFStruct_InitListFV(&list, sData);
        if (rc) {
            ok = 0;
        } else {
            for (int i = 0; rc == 0 && strings[i]; i++)
                rc = GCFStruct_AppendStringListFV(list, strings[i]);
            if (rc == 0) {
                if (GCFStruct_AppendFV(gcf, list) == 0) {
                    if (!Ctemicscpapi::send(gcf, 0))
                        ok = 0;
                } else {
                    ok = 0;
                    GCFStruct_FreeFV(list);
                }
            } else {
                ok = 0;
                GCFStruct_FreeFV(list);
            }
        }
        if (GCFStruct_FreeGCFStruct(gcf))
            ok = 0;
    } else {
        ok = 0;
    }
    return ok;
}
