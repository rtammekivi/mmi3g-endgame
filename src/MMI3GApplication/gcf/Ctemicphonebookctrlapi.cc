/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphonebookctrlapi.h"

extern const CHBTraceInfo tracePhonebookCtrlApi __asm__("d_09d83584");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *block) __asm__("FUN_0807e3c4");
void *hbMemset(void *dst, int value, unsigned size) __asm__("FUN_0804b7cc");
unsigned hbStrlen(const char *s) __asm__("FUN_08048f00");
char *hbStrcpy(char *dst, const char *src) __asm__("FUN_08048cd0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sMapGCFMessageToApiS[] __asm__("s_099ea008");
extern const char sDataCtrlGetPhonebooks[] __asm__("s_099ea03c");
extern const char sData[] __asm__("s_099ea054");
extern const char sResult[] __asm__("s_099ea05c");
extern const char sDataCtrlOk[] __asm__("s_099ea064");
extern const char sMapGCFMessageToApiErrorSendingMessageS[] __asm__("s_099ea074");
extern const char sParseTelephonebookListParseList[] __asm__("s_099ea180");
extern const char sParseTelephonebookListErrorS[] __asm__("s_099ea1c0");
extern const char sParseTelephonebookListNotAbleToParseForSI[] __asm__("s_099ea1fc");
extern const char sPhonebookName[] __asm__("s_099ea24c");
extern const char sPhonebookType[] __asm__("s_099ea25c");
extern const char sAssignedPhone[] __asm__("s_099ea26c");
extern const char sParseTelephonebookListOneListIsNull[] __asm__("s_099ea27c");
extern const char sParseTelephonebookListListHaveDifferenSizes[] __asm__("s_099ea2c4");
extern const char sParseTelephonebookListReturnTelephoneListIsNull[] __asm__("s_099ea310");
extern const char sParseTelephoneListNoMemoryForCPhoneBookName[] __asm__("s_099ea360");
extern const char sDataTypeBtPhone[] __asm__("s_099ea3ac");
extern const char sDataTypeOther[] __asm__("s_099ea3c0");
extern const char sParseTelephoneListNoMemoryForCPhoneBookCorrespondingName[] __asm__("s_099ea3d0");
extern const char sDataCtrlSendData[] __asm__("s_099ea428");
extern const char sSendStringArrayWasCalled[] __asm__("s_099ea43c");

void Ctemicphonebookctrlapi::mapGCFMessageToApi(CtemicscpapiListener *, const CHBString &name, GCFStruct *gcf,
                                                CtemicscpCallback *)
{
    CtemicphonebookInfo *parsed = 0;
    unsigned count = 0;
    unsigned i = 0;
    CHBTrace trace(&tracePhonebookCtrlApi);
    trace.info(sMapGCFMessageToApiS, name.c_str());
    if (gcf) {
        if (gcf->type == 2 && gcf->dest->name && StarRec_PAL_strcmp(gcf->dest->name, sDataCtrlGetPhonebooks) == 0) {
            m_mutex.lock(-1);
            if (!m_phonebooks) {
                parsed = parsePhonebooks(gcf, &count);
                if (!m_phonebooks) {
                    m_phonebooks = parsed;
                    m_count = count;
                } else {
                    for (i = 0; i < count; i++) {
                        if (parsed[i].correspondingName)
                            hbFree(parsed[i].correspondingName);
                        if (parsed[i].name)
                            hbFree(parsed[i].name);
                    }
                    hbFree(parsed);
                }
            }
            m_mutex.unlock();
        } else if (gcf->type == 2 && gcf->dest->name && StarRec_PAL_strcmp(gcf->dest->name, sData) == 0) {
            char *result = 0;
            if (GCFStruct_GetIdentifier(gcf, sResult, &result) == 0) {
                if (StarRec_PAL_strcmp(sDataCtrlOk, result) != 0)
                    trace.error(sMapGCFMessageToApiErrorSendingMessageS, result);
            }
        }
    }
}

CtemicphonebookInfo *Ctemicphonebookctrlapi::parsePhonebooks(GCFStruct *gcf, unsigned *count)
{
    CtemicphonebookInfo *phonebooks = 0;
    CHBTrace trace(&tracePhonebookCtrlApi);
    trace.info(sParseTelephonebookListParseList);
    GCFFV *names = 0;
    GCFFV *types = 0;
    GCFFV *assigned = 0;
    unsigned nameCount = 0;
    unsigned typeCount = 0;
    unsigned assignedCount = 0;
    char *result = 0;
    int rc;
    if (((gcf == 0) | (count == 0)) != 0)
        return 0;
    rc = GCFStruct_GetIdentifier(gcf, sResult, &result);
    if (rc == 0) {
    if (StarRec_PAL_strcmp(sDataCtrlOk, result) != 0) {
        trace.error(sParseTelephonebookListErrorS, result);
        return 0;
    }
    } else {
        trace.error(sParseTelephonebookListNotAbleToParseForSI, sResult, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sPhonebookName, &names);
    if (rc) {
        trace.error(sParseTelephonebookListNotAbleToParseForSI, sPhonebookName, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sPhonebookType, &types);
    if (rc) {
        trace.error(sParseTelephonebookListNotAbleToParseForSI, sPhonebookType, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sAssignedPhone, &assigned);
    if (rc) {
        return 0;
    }
    if (!names || !types || !assigned) {
        trace.error(sParseTelephonebookListOneListIsNull);
        return 0;
    }
    if (GCFStruct_GetListLength(names, &nameCount))
        return 0;
    if (GCFStruct_GetListLength(types, &typeCount))
        return 0;
    if (GCFStruct_GetListLength(assigned, &assignedCount))
        return 0;
    if (nameCount != typeCount || nameCount != assignedCount) {
        trace.error(sParseTelephonebookListListHaveDifferenSizes);
        return 0;
    }
    if (names->valueType != 5 || types->valueType != 5 || assigned->valueType != 5)
        return 0;
    *count = nameCount;
    phonebooks = (CtemicphonebookInfo *)hbMalloc(nameCount * sizeof(CtemicphonebookInfo));
    if (!phonebooks) {
        trace.error(sParseTelephonebookListReturnTelephoneListIsNull);
        return 0;
    }
    hbMemset(phonebooks, 0, *count * sizeof(CtemicphonebookInfo));
    GCFFV *fv;
    unsigned i;
    for (fv = (GCFFV *)names->value, i = 0; fv && i < nameCount; fv = fv->next, i++) {
        if (fv->valueType != 2) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phonebooks[j].name)
                    hbFree(phonebooks[j].name);
            }
            hbFree(phonebooks);
            return 0;
        }
        phonebooks[i].name = (char *)hbMalloc(hbStrlen(fv->value) + 1);
        if (!phonebooks[i].name) {
            trace.error(sParseTelephoneListNoMemoryForCPhoneBookName);
            for (unsigned j = 0; j < nameCount; j++) {
                if (phonebooks[j].name)
                    hbFree(phonebooks[j].name);
                if (phonebooks[j].correspondingName)
                    hbFree(phonebooks[j].correspondingName);
            }
            hbFree(phonebooks);
            return 0;
        }
        hbStrcpy(phonebooks[i].name, fv->value);
    }
    for (fv = (GCFFV *)types->value, i = 0; fv && i < typeCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phonebooks[j].name)
                    hbFree(phonebooks[j].name);
            }
            hbFree(phonebooks);
            return 0;
        }
        if (StarRec_PAL_strcmp(sDataTypeBtPhone, fv->value) == 0)
            phonebooks[i].type = 0;
        else if (StarRec_PAL_strcmp(sDataTypeOther, fv->value) == 0)
            phonebooks[i].type = 1;
        else {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phonebooks[j].name)
                    hbFree(phonebooks[j].name);
            }
            hbFree(phonebooks);
            return 0;
        }
    }
    for (fv = (GCFFV *)assigned->value, i = 0; fv && i < assignedCount; fv = fv->next, i++) {
        if (fv->valueType != 2) {
            for (unsigned j = 0; j < nameCount; j++) {
                if (phonebooks[j].name)
                    hbFree(phonebooks[j].name);
                if (phonebooks[j].correspondingName)
                    hbFree(phonebooks[j].correspondingName);
            }
            hbFree(phonebooks);
            return 0;
        }
        phonebooks[i].correspondingName = (char *)hbMalloc(hbStrlen(fv->value) + 1);
        if (!phonebooks[i].correspondingName) {
            trace.error(sParseTelephoneListNoMemoryForCPhoneBookCorrespondingName);
            for (unsigned j = 0; j < nameCount; j++) {
                if (phonebooks[j].name)
                    hbFree(phonebooks[j].name);
                if (phonebooks[j].correspondingName)
                    hbFree(phonebooks[j].correspondingName);
            }
            hbFree(phonebooks);
            return 0;
        }
        hbStrcpy(phonebooks[i].correspondingName, fv->value);
    }
    return phonebooks;
}

int Ctemicphonebookctrlapi::sendStringArray(const char **strings)
{
    int rc = 0;
    CHBString cmd(sDataCtrlSendData);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    int ok = 1;
    GCFFV *list = 0;
    CHBTrace trace(&tracePhonebookCtrlApi);
    trace.info(sSendStringArrayWasCalled);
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
