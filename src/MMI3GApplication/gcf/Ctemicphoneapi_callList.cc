/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphoneapi.h"

extern "C" int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *p) __asm__("FUN_0807e3c4");
extern const CHBTraceInfo tracePhoneApi __asm__("d_09d835a8");
extern const char sIdList[] __asm__("s_099ed74c");
extern const char sStateList[] __asm__("s_099ed75c");
extern const char sTypeList[] __asm__("s_099ed76c");
extern const char sNumberList[] __asm__("s_099ed77c");
extern const char sNumberTypeList[] __asm__("s_099ed788");
extern const char sNameList[] __asm__("s_099ed79c");
extern const char sConferenceList[] __asm__("s_099ed7ac");
extern const char sReleaseCauseList[] __asm__("s_099ed7bc");
extern const char sPhoneCallStateIdle[] __asm__("s_099ed7d0");
extern const char sPhoneCallStateRinging[] __asm__("s_099ed7e8");
extern const char sPhoneCallStateDialling[] __asm__("s_099ed800");
extern const char sPhoneCallStateAlerting[] __asm__("s_099ed81c");
extern const char sPhoneCallStateActive[] __asm__("s_099ed838");
extern const char sPhoneCallStateOnHold[] __asm__("s_099ed850");
extern const char sPhoneCallStateWaiting[] __asm__("s_099ed868");
extern const char sPhoneCallTypeUndefined[] __asm__("s_099ed880");
extern const char sPhoneCallTypeNormal[] __asm__("s_099ed89c");
extern const char sPhoneCallTypeEmergency[] __asm__("s_099ed8b4");
extern const char sPhoneReleaseCauseUnknown[] __asm__("s_099ed8d0");
extern const char sPhoneReleaseCauseBusy[] __asm__("s_099ed8ec");
extern const char sPhoneReleaseCauseNoCarrier[] __asm__("s_099ed904");
extern const char sPhoneReleaseCauseNoDialtone[] __asm__("s_099ed924");
extern const char sPhoneReleaseCauseNoAnswer[] __asm__("s_099ed944");
extern const char sPhoneReleaseCauseRejected[] __asm__("s_099ed964");

CtemicphoneCall *Ctemicphoneapi::getCallList(GCFStruct *gcf, int *count)
{
    register int zero __asm__("r0") = 0;
    GCFFV *idList = (GCFFV *)zero;
    GCFFV *stateList = (GCFFV *)zero;
    GCFFV *typeList = (GCFFV *)zero;
    GCFFV *numberList = (GCFFV *)zero;
    GCFFV *numberTypeList = (GCFFV *)zero;
    GCFFV *nameList = (GCFFV *)zero;
    GCFFV *conferenceList = (GCFFV *)zero;
    GCFFV *releaseCauseList = (GCFFV *)zero;
    unsigned idCount = zero;
    unsigned stateCount = zero;
    unsigned typeCount = zero;
    unsigned numberCount = zero;
    unsigned numberTypeCount = zero;
    unsigned nameCount = zero;
    unsigned conferenceCount = zero;
    unsigned releaseCauseCount = zero;
    CtemicphoneCall *calls = 0;
    CHBTrace trace(&tracePhoneApi);
    if (!gcf)
        return 0;
    if (!count)
        return 0;
    *count = 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sIdList, &idList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sStateList, &stateList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sTypeList, &typeList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sNumberList, &numberList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sNumberTypeList, &numberTypeList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sNameList, &nameList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sConferenceList, &conferenceList))
        return 0;
    if (GCFStruct_GetNextFV4Name(gcf->params, sReleaseCauseList, &releaseCauseList))
        return 0;
    if (!idList || !stateList || !typeList || !numberList || !numberTypeList || !nameList || !conferenceList || !releaseCauseList)
        return 0;
    if (GCFStruct_GetListLength(idList, &idCount))
        return 0;
    if (GCFStruct_GetListLength(stateList, &stateCount))
        return 0;
    if (GCFStruct_GetListLength(typeList, &typeCount))
        return 0;
    if (GCFStruct_GetListLength(numberList, &numberCount))
        return 0;
    if (GCFStruct_GetListLength(numberTypeList, &numberTypeCount))
        return 0;
    if (GCFStruct_GetListLength(nameList, &nameCount))
        return 0;
    if (GCFStruct_GetListLength(conferenceList, &conferenceCount))
        return 0;
    if (GCFStruct_GetListLength(releaseCauseList, &releaseCauseCount))
        return 0;
    if (idCount != stateCount || idCount != typeCount || idCount != numberCount || idCount != numberTypeCount || idCount != nameCount || idCount != conferenceCount || idCount != releaseCauseCount)
        return 0;
    if (idList->valueType != 5 || stateList->valueType != 5 || typeList->valueType != 5 || numberList->valueType != 5 || numberTypeList->valueType != 5 || nameList->valueType != 5 || conferenceList->valueType != 5 || releaseCauseList->valueType != 5)
        return 0;
    *count = idCount;
    calls = (CtemicphoneCall *)hbMalloc(idCount * sizeof(CtemicphoneCall));
    if (!calls)
        return 0;
    GCFFV *fv;
    unsigned i;
    bool complete;
    for (fv = (GCFFV *)idList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 3) {
            hbFree(calls);
            return 0;
        }
        calls[i].id = *(int *)&fv->value;
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)stateList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 1) {
            hbFree(calls);
            return 0;
        }
        if (!fv->value) {
            hbFree(calls);
            return 0;
        }
        if (StarRec_PAL_strcmp(sPhoneCallStateIdle, fv->value) == 0) {
            calls[i].state = 0;
        } else if (StarRec_PAL_strcmp(sPhoneCallStateRinging, fv->value) == 0) {
            calls[i].state = 1;
        } else if (StarRec_PAL_strcmp(sPhoneCallStateDialling, fv->value) == 0) {
            calls[i].state = 2;
        } else if (StarRec_PAL_strcmp(sPhoneCallStateAlerting, fv->value) == 0) {
            calls[i].state = 3;
        } else if (StarRec_PAL_strcmp(sPhoneCallStateActive, fv->value) == 0) {
            calls[i].state = 4;
        } else if (StarRec_PAL_strcmp(sPhoneCallStateOnHold, fv->value) == 0) {
            calls[i].state = 5;
        } else if (StarRec_PAL_strcmp(sPhoneCallStateWaiting, fv->value) == 0) {
            calls[i].state = 6;
        } else {
            hbFree(calls);
            return 0;
        }
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)typeList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 1) {
            hbFree(calls);
            return 0;
        }
        if (!fv->value) {
            hbFree(calls);
            return 0;
        }
        if (StarRec_PAL_strcmp(sPhoneCallTypeUndefined, fv->value) == 0) {
            calls[i].type = 0;
        } else if (StarRec_PAL_strcmp(sPhoneCallTypeNormal, fv->value) == 0) {
            calls[i].type = 1;
        } else if (StarRec_PAL_strcmp(sPhoneCallTypeEmergency, fv->value) == 0) {
            calls[i].type = 2;
        } else {
            hbFree(calls);
            return 0;
        }
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)numberList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 2) {
            hbFree(calls);
            return 0;
        }
        calls[i].number = fv->value;
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)numberTypeList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 3) {
            hbFree(calls);
            return 0;
        }
        calls[i].numberType = *(int *)&fv->value;
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)nameList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 2) {
            hbFree(calls);
            return 0;
        }
        calls[i].name = fv->value;
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)conferenceList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 3) {
            hbFree(calls);
            return 0;
        }
        calls[i].conference = *(int *)&fv->value;
        fv = fv->next;
    }
    complete = i == nameCount;
    for (fv = (GCFFV *)releaseCauseList->value, i = 0; fv && i < nameCount; i++) {
        if (fv->valueType != 1) {
            hbFree(calls);
            return 0;
        }
        if (!fv->value) {
            hbFree(calls);
            return 0;
        }
        if (StarRec_PAL_strcmp(sPhoneReleaseCauseUnknown, fv->value) == 0) {
            calls[i].releaseCause = 0;
        } else if (StarRec_PAL_strcmp(sPhoneReleaseCauseBusy, fv->value) == 0) {
            calls[i].releaseCause = 1;
        } else if (StarRec_PAL_strcmp(sPhoneReleaseCauseNoCarrier, fv->value) == 0) {
            calls[i].releaseCause = 2;
        } else if (StarRec_PAL_strcmp(sPhoneReleaseCauseNoDialtone, fv->value) == 0) {
            calls[i].releaseCause = 3;
        } else if (StarRec_PAL_strcmp(sPhoneReleaseCauseNoAnswer, fv->value) == 0) {
            calls[i].releaseCause = 4;
        } else if (StarRec_PAL_strcmp(sPhoneReleaseCauseRejected, fv->value) == 0) {
            calls[i].releaseCause = 5;
        } else {
            calls[i].releaseCause = 0;
        }
        fv = fv->next;
    }
    complete = i == nameCount;
    return calls;
}
