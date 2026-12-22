/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphonectrlapi.h"

extern const CHBTraceInfo tracePhoneCtrlApi __asm__("d_09d8359c");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *block) __asm__("FUN_0807e3c4");
void *hbMemset(void *dst, int value, unsigned size) __asm__("FUN_0804b7cc");
unsigned hbStrlen(const char *s) __asm__("FUN_08048f00");
char *hbStrcpy(char *dst, const char *src) __asm__("FUN_08048cd0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sMapGCFMessageToApiS[] __asm__("s_099ec7f0");
extern const char sPhoneCtrlGetPhones[] __asm__("s_099ec820");
extern const char sData[] __asm__("s_099ec834");
extern const char sError[] __asm__("s_099ec83c");
extern const char sSendDataErrorNone[] __asm__("s_099ec844");
extern const char sResult[] __asm__("s_099ec85c");
extern const char sPhoneCtrlOk[] __asm__("s_099ec864");
extern const char sPhoneName[] __asm__("s_099ec874");
extern const char sPhoneType[] __asm__("s_099ec880");
extern const char sPhoneDisposition[] __asm__("s_099ec88c");
extern const char sParseTelephoneListNoMemoryFoCPhoneName[] __asm__("s_099ec8a0");
extern const char sPhoneTypeBt[] __asm__("s_099ec8e4");
extern const char sPhoneTypeNad[] __asm__("s_099ec8f4");
extern const char sPhoneTypeCraddle[] __asm__("s_099ec904");
extern const char sPhoneTypePeiker[] __asm__("s_099ec918");
extern const char sPhoneDisposStatic[] __asm__("s_099ec92c");
extern const char sPhoneDisposDynamic[] __asm__("s_099ec940");
extern const char sPhoneCtrlSendData[] __asm__("s_099ec958");

void Ctemicphonectrlapi::mapGCFMessageToApi(CtemicscpapiListener *, const CHBString &name, GCFStruct *gcf,
                                                CtemicscpCallback *)
{
    CtemicphoneInfo *parsed = 0;
    unsigned count = 0;
    unsigned i = 0;
    CHBTrace trace(&tracePhoneCtrlApi);
    trace.info(sMapGCFMessageToApiS, name.c_str());
    if (gcf) {
        if (gcf->type == 2 && gcf->dest->name && StarRec_PAL_strcmp(gcf->dest->name, sPhoneCtrlGetPhones) == 0) {
            m_mutex.lock(-1);
            if (!m_phones) {
                parsed = parsePhones(gcf, &count);
                if (!m_phones) {
                    m_phones = parsed;
                    m_count = count;
                } else {
                    for (; i < count; i++) {
                        if (parsed[i].name)
                            hbFree(parsed[i].name);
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

CtemicphoneInfo *Ctemicphonectrlapi::parsePhones(GCFStruct *gcf, unsigned *count)
{
    CtemicphoneInfo *phones = 0;
    CHBTrace trace(&tracePhoneCtrlApi);
    GCFFV *names = 0;
    GCFFV *types = 0;
    GCFFV *dispositions = 0;
    unsigned nameCount = 0;
    unsigned typeCount = 0;
    unsigned dispositionCount = 0;
    char *result = 0;
    int rc;
    if (((gcf == 0) | (count == 0)) != 0)
        return 0;
    rc = GCFStruct_GetIdentifier(gcf, sResult, &result);
    if (rc == 0) {
    if (StarRec_PAL_strcmp(sPhoneCtrlOk, result) != 0) {
        return 0;
    }
    } else {
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sPhoneName, &names);
    if (rc) {
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sPhoneType, &types);
    if (rc) {
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sPhoneDisposition, &dispositions);
    if (rc) {
        return 0;
    }
    if (!names || !types || !dispositions) {
        return 0;
    }
    if (GCFStruct_GetListLength(names, &nameCount))
        return 0;
    if (GCFStruct_GetListLength(types, &typeCount))
        return 0;
    if (GCFStruct_GetListLength(dispositions, &dispositionCount))
        return 0;
    if (nameCount != typeCount || nameCount != dispositionCount) {
        return 0;
    }
    if (names->valueType != 5 || types->valueType != 5 || dispositions->valueType != 5)
        return 0;
    *count = nameCount;
    phones = (CtemicphoneInfo *)hbMalloc(nameCount * sizeof(CtemicphoneInfo));
    if (!phones) {
        return 0;
    }
    hbMemset(phones, 0, *count * sizeof(CtemicphoneInfo));
    GCFFV *fv;
    unsigned i;
    for (fv = (GCFFV *)names->value, i = 0; fv && i < nameCount; fv = fv->next, i++) {
        if (fv->valueType != 2) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phones[j].name)
                    hbFree(phones[j].name);
            }
            hbFree(phones);
            return 0;
        }
        phones[i].name = (char *)hbMalloc(hbStrlen(fv->value) + 1);
        if (!phones[i].name) {
            unsigned j = 0;
            trace.error(sParseTelephoneListNoMemoryFoCPhoneName);
            for (; j < nameCount; j++) {
                if (phones[j].name)
                    hbFree(phones[j].name);
            }
            hbFree(phones);
            return 0;
        }
        hbStrcpy(phones[i].name, fv->value);
    }
    for (fv = (GCFFV *)types->value, i = 0; fv && i < typeCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phones[j].name)
                    hbFree(phones[j].name);
            }
            hbFree(phones);
            return 0;
        }
        if (StarRec_PAL_strcmp(sPhoneTypeBt, fv->value) == 0)
            phones[i].type = 0;
        else if (StarRec_PAL_strcmp(sPhoneTypeNad, fv->value) == 0)
            phones[i].type = 1;
        else if (StarRec_PAL_strcmp(sPhoneTypeCraddle, fv->value) == 0)
            phones[i].type = 2;
        else if (StarRec_PAL_strcmp(sPhoneTypePeiker, fv->value) == 0)
            phones[i].type = 3;
        else {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phones[j].name)
                    hbFree(phones[j].name);
            }
            hbFree(phones);
            return 0;
        }
    }
    for (fv = (GCFFV *)dispositions->value, i = 0; fv && i < dispositionCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phones[j].name)
                    hbFree(phones[j].name);
            }
            hbFree(phones);
            return 0;
        }
        if (StarRec_PAL_strcmp(sPhoneDisposStatic, fv->value) == 0)
            phones[i].disposition = 0;
        else if (StarRec_PAL_strcmp(sPhoneDisposDynamic, fv->value) == 0)
            phones[i].disposition = 1;
        else {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phones[j].name)
                    hbFree(phones[j].name);
            }
            hbFree(phones);
            return 0;
        }
    }
    return phones;
}

int Ctemicphonectrlapi::sendStringArray(const char **strings)
{
    int rc = 0;
    CHBString cmd(sPhoneCtrlSendData);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    int ok = 1;
    GCFFV *list = 0;
    CHBTrace trace(&tracePhoneCtrlApi);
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
