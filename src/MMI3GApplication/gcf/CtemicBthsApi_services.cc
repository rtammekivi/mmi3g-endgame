/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceOnCallForward __asm__("d_09d786e4");
extern const CHBTraceInfo traceRespCLIR __asm__("d_09d78594");
extern const CHBTraceInfo traceOnCLIR __asm__("d_09d785a0");
extern const CHBTraceInfo traceRespPbkGetBooks __asm__("d_09d78690");
extern const CHBTraceInfo traceRespCallForward __asm__("d_09d786d8");
extern const CHBTraceInfo traceRespFacilityLock __asm__("d_09d786f0");
extern const CHBTraceInfo traceOnCallBarring __asm__("d_09d78708");
extern const CHBTraceInfo traceOnChangeUnlockCode __asm__("d_09d78720");

extern const char sPasswd[] __asm__("s_09961590");
extern const char sResult[] __asm__("s_099627d4");
extern const char sLockCodeType[] __asm__("s_09962a88");
extern const char sLockCode[] __asm__("s_09962ad4");
extern const char sMode[] __asm__("s_099637ec");
extern const char sStateList[] __asm__("s_099639d8");
extern const char sNumberList[] __asm__("s_0996436c");
extern const char sType[] __asm__("s_099654fc");
extern const char sOnChangeUnlockCodeGcfStructIsNull[] __asm__("s_099659ec");
extern const char sNewLockCode[] __asm__("s_09965a24");
extern const char sOnChangeUnlockCodeNotAbleToParseMessage[] __asm__("s_09965a34");
extern const char sOnChangeUnlockCodeCallbackDoesNotWorkedCorrect[] __asm__("s_09965a74");
extern const char sOnCallBarringGcfStructIsNull[] __asm__("s_09965abc");
extern const char sOnCallBarringNotAbleToParseMessage[] __asm__("s_09965af0");
extern const char sClass[] __asm__("s_09965b2c");
extern const char sOnCallBarringCallbackDoesNotWorkedCorrect[] __asm__("s_09965b34");
extern const char sEventCallbarring[] __asm__("s_09965b78");
extern const char sClassList[] __asm__("s_09965b8c");
extern const char sTypeList[] __asm__("s_09965b98");
extern const char sRespCallBarringErrorCannotCreateList[] __asm__("s_09965ba4");
extern const char sRespCallBarringErrorAppendingData[] __asm__("s_09965be0");
extern const char sRespCallBarringErrorAppendingList[] __asm__("s_09965c18");
extern const char sOnCallForwardGcfStructIsNull[] __asm__("s_09965c50");
extern const char sReason[] __asm__("s_09965c84");
extern const char sOnCallForwardNotAbleToParseMessage[] __asm__("s_09965c8c");
extern const char sNumber[] __asm__("s_09963b60");
extern const char sTime[] __asm__("s_09965cc8");
extern const char sOnCallForwardTimeNotFound[] __asm__("s_09965cd0");
extern const char sOnCallForwardCallbackDoesNotWorkedCorrect[] __asm__("s_09965d20");
extern const char sEventCallforward[] __asm__("s_09965d64");
extern const char sReasonList[] __asm__("s_09965d78");
extern const char sTimeList[] __asm__("s_09965d84");
extern const char sRespCallForwardErrorCannotCreateList[] __asm__("s_09965d90");
extern const char sRespCallForwardErrorAppendingData[] __asm__("s_09965dcc");
extern const char sRespCallForwardErrorAppendingList[] __asm__("s_09965e04");
extern const char sOnCLIRGcfStructIsNull[] __asm__("s_09965e3c");
extern const char sSetting[] __asm__("s_09965e68");
extern const char sOnCLIRNotAbleToParseMessage[] __asm__("s_09965e70");
extern const char sClirAsSubscribed[] __asm__("s_09965ea4");
extern const char sClirInvoke[] __asm__("s_09965eb8");
extern const char sClirSuppress[] __asm__("s_09965ec4");
extern const char sOnCLIRCallbackDoesNotWorkedCorrect[] __asm__("s_09965ed4");
extern const char sOnGetCLIRWasCalled[] __asm__("s_09965f10");
extern const char sOnGetCLIRGcfStructIsNull[] __asm__("s_09965f38");
extern const char sOnGetCLIRCallbackDoesNotWorkedCorrect[] __asm__("s_09965f68");
extern const char sEventClir[] __asm__("s_09965fa8");
extern const char sRespCLIRDontGotAGcfStruct[] __asm__("s_09965fb8");
extern const char sServiceStatus[] __asm__("s_09965fec");
extern const char sClirNotProvided[] __asm__("s_09965ffc");
extern const char sClirPermanent[] __asm__("s_09966010");
extern const char sClirUnknown[] __asm__("s_09966020");
extern const char sClirTempRestricted[] __asm__("s_09966030");
extern const char sClirTempProvided[] __asm__("s_09966048");
extern const char sRespCLIRErrorAppendingData[] __asm__("s_0996605c");
extern const char sEventCallwaiting[] __asm__("s_09966140");
extern const char sRespCallWaitingErrorCannotCreateList[] __asm__("s_09966154");
extern const char sRespCallWaitingErrorAppendingData[] __asm__("s_09966190");
extern const char sRespCallWaitingErrorAppendingList[] __asm__("s_099661c8");
extern const char sPhonebookList[] __asm__("s_09966334");
extern const char sRespPbkGetBooksErrorCannotCreateList[] __asm__("s_09966344");
extern const char sRespPbkGetBooksErrorAppendingValueToList[] __asm__("s_09966380");
extern const char sRespPbkGetBooksErrorAppendingData[] __asm__("s_099663c0");

void CtemicBthsApi::onChangeUnlockCode(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnChangeUnlockCode);
    if (callback) {
        if (!gcf)
            trace.error(sOnChangeUnlockCodeGcfStructIsNull);
        else {
            char *type = 0;
            char *newCode = 0;
            char *code = 0;
            if (GCFStruct_GetIdentifier(gcf, sLockCodeType, &type)
                || GCFStruct_GetString(gcf, sNewLockCode, &newCode)
                || GCFStruct_GetString(gcf, sLockCode, &code))
                trace.error(sOnChangeUnlockCodeNotAbleToParseMessage);
            else if (callback->onChangeUnlockCode(bthsEnumValue(bthsLockTypeNames, type), newCode, code, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnChangeUnlockCodeCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onCallBarring(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnCallBarring);
    if (callback) {
        if (!gcf)
            trace.error(sOnCallBarringGcfStructIsNull);
        else {
            char *type = 0;
            char *mode = 0;
            char *password = 0;
            int service = 0;
            if (GCFStruct_GetIdentifier(gcf, sType, &type) || GCFStruct_GetIdentifier(gcf, sMode, &mode))
                trace.error(sOnCallBarringNotAbleToParseMessage);
            else {
                GCFStruct_GetString(gcf, sPasswd, &password);
                getIntValue(gcf, sClass, &service);
                if (callback->onCallBarring(bthsEnumValue(bthsBarringTypeNames, type), bthsEnumValue(bthsLockModeNames, mode), password, service, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnCallBarringCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

int CtemicBthsApi::respFacilityLock(const SApiFacilityLock *locks, unsigned count, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    CHBTrace trace(&traceRespFacilityLock);
    GCFStruct *gcf = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventCallbarring);
    else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        GCFFV *modes = 0;
        GCFFV *services = 0;
        GCFFV *types = 0;
        if (GCFStruct_InitListFV(&modes, sStateList) || GCFStruct_InitListFV(&services, sClassList)
            || GCFStruct_InitListFV(&types, sTypeList)) {
            trace.error(sRespCallBarringErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIdentListFV(modes, bthsEnumName(bthsLockModeNames, locks[i].mode))
                    || GCFStruct_AppendIntListFV(services, locks[i].service)
                    || GCFStruct_AppendIdentListFV(types, bthsEnumName(bthsBarringTypeNames, locks[i].type))) {
                    trace.error(sRespCallBarringErrorAppendingData);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (GCFStruct_AppendFV(gcf, types) || GCFStruct_AppendFV(gcf, modes)
                    || GCFStruct_AppendFV(gcf, services)) {
                    trace.error(sRespCallBarringErrorAppendingList);
                    ok = 0;
                }
            }
        }
        if (ok) {
            if (ref)
                ok = sendResultResp(result, &gcf);
            else
                ok = sendGCF(&gcf);
        } else
            freeGCF(&gcf);
    } else
        ok = 0;
    return ok;
}

void CtemicBthsApi::onCallForward(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    int ok = 1;
    CHBTrace trace(&traceOnCallForward);
    if (callback) {
        if (!gcf)
            trace.error(sOnCallForwardGcfStructIsNull);
        else {
            char *reasonText = 0;
            char *modeText = 0;
            char *number = 0;
            int numberType = 0;
            int service = 0;
            int time = 0;
            int mode;
            int reason;
            if (GCFStruct_GetIdentifier(gcf, sReason, &reasonText) || GCFStruct_GetIdentifier(gcf, sMode, &modeText)
                || getIntValue(gcf, sClass, &service)) {
                trace.error(sOnCallForwardNotAbleToParseMessage);
                ok = 0;
            } else {
                mode = bthsEnumValue(bthsServiceModeNames, modeText);
                if (mode != 2) {
                    if (GCFStruct_GetString(gcf, sNumber, &number) || getIntValue(gcf, sType, &numberType)) {
                        trace.error(sOnCallForwardNotAbleToParseMessage);
                        ok = 0;
                    }
                }
                reason = bthsEnumValue(bthsForwardReasonNames, reasonText);
                if (reason == 2 && getIntValue(gcf, sTime, &time)) {
                    trace.error(sOnCallForwardTimeNotFound);
                    ok = 0;
                }
            }
            if (ok) {
                if (mode != 2) {
                    if (callback->onCallForward(reason, mode, number, numberType, service, time, new CtemicGcfRef(gcf)) != 1)
                        trace.error(sOnCallForwardCallbackDoesNotWorkedCorrect);
                } else {
                    if (callback->onCallForward(bthsEnumValue(bthsForwardReasonNames, reasonText), service, new CtemicGcfRef(gcf)) != 1)
                        trace.error(sOnCallForwardCallbackDoesNotWorkedCorrect);
                }
            }
        }
    }
}

int CtemicBthsApi::respCallForward(const SApiCallForward *list, unsigned count, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespCallForward);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventCallforward);
    else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        GCFFV *reasons = 0;
        GCFFV *states = 0;
        GCFFV *services = 0;
        GCFFV *numbers = 0;
        GCFFV *types = 0;
        GCFFV *times = 0;
        if (GCFStruct_InitListFV(&reasons, sReasonList) || GCFStruct_InitListFV(&states, sStateList)
            || GCFStruct_InitListFV(&services, sClassList) || GCFStruct_InitListFV(&numbers, sNumberList)
            || GCFStruct_InitListFV(&types, sTypeList) || GCFStruct_InitListFV(&times, sTimeList)) {
            trace.error(sRespCallForwardErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIdentListFV(reasons, bthsEnumName(bthsForwardReasonNames, list[i].reason))
                    || GCFStruct_AppendIntListFV(states, list[i].state)
                    || GCFStruct_AppendIntListFV(services, list[i].service)
                    || GCFStruct_AppendStringListFV(numbers, list[i].number.c_str())
                    || GCFStruct_AppendIntListFV(types, list[i].type)
                    || GCFStruct_AppendIntListFV(times, list[i].time)) {
                    trace.error(sRespCallForwardErrorAppendingData);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (GCFStruct_AppendFV(gcf, reasons) || GCFStruct_AppendFV(gcf, states)
                    || GCFStruct_AppendFV(gcf, services) || GCFStruct_AppendFV(gcf, numbers)
                    || GCFStruct_AppendFV(gcf, types) || GCFStruct_AppendFV(gcf, times)) {
                    trace.error(sRespCallForwardErrorAppendingList);
                    ok = 0;
                }
            }
        }
        if (ok) {
            if (ref)
                ok = sendResultResp(result, &gcf);
            else
                ok = sendGCF(&gcf);
        }
    } else
        ok = 0;
    freeGCF(&gcf);
    return ok;
}

void CtemicBthsApi::onCLIR(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnCLIR);
    if (callback) {
        if (!gcf)
            trace.error(sOnCLIRGcfStructIsNull);
        else {
            char *setting = 0;
            int mode = 3;
            if (GCFStruct_GetIdentifier(gcf, sSetting, &setting))
                trace.error(sOnCLIRNotAbleToParseMessage);
            else {
                if (!StarRec_PAL_strcmp(setting, sClirAsSubscribed))
                    mode = 0;
                else if (!StarRec_PAL_strcmp(setting, sClirInvoke))
                    mode = 1;
                else if (!StarRec_PAL_strcmp(setting, sClirSuppress))
                    mode = 2;
                if (callback->onCLIR(mode, new CtemicGcfRef(gcf)) != 1)
                    trace.info(sOnCLIRCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onGetCLIR(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnCLIR);
    trace.info(sOnGetCLIRWasCalled);
    if (callback) {
        if (!gcf)
            trace.error(sOnGetCLIRGcfStructIsNull);
        else if (callback->onCLIR(3, new CtemicGcfRef(gcf)) != 1)
            trace.info(sOnGetCLIRCallbackDoesNotWorkedCorrect);
    }
}

int CtemicBthsApi::respCLIR(int setting, int status, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    int ok = 1;
    CHBTrace trace(&traceRespCLIR);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventClir);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespCLIRDontGotAGcfStruct);
    else {
        int error = 0;
        switch (setting) {
        case 0:
            error = GCFStruct_AppendIdentFV(gcf, sSetting, sClirAsSubscribed);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sSetting, sClirInvoke);
            break;
        case 2:
            error = GCFStruct_AppendIdentFV(gcf, sSetting, sClirSuppress);
            break;
        }
        if (!error) {
            switch (status) {
            case 0:
                error = GCFStruct_AppendIdentFV(gcf, sServiceStatus, sClirNotProvided);
                break;
            case 1:
                error = GCFStruct_AppendIdentFV(gcf, sServiceStatus, sClirPermanent);
                break;
            case 2:
                error = GCFStruct_AppendIdentFV(gcf, sServiceStatus, sClirUnknown);
                break;
            case 3:
                error = GCFStruct_AppendIdentFV(gcf, sServiceStatus, sClirTempRestricted);
                break;
            case 4:
                error = GCFStruct_AppendIdentFV(gcf, sServiceStatus, sClirTempProvided);
                break;
            }
        }
        if (error || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
            trace.info(sRespCLIRErrorAppendingData);
            ok = 0;
        } else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return ok;
}

int CtemicBthsApi::respCallWaitingState(const SApiServiceState *states, unsigned count, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespCallForward);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventCallwaiting);
    else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        GCFFV *stateList = 0;
        GCFFV *services = 0;
        if (GCFStruct_InitListFV(&stateList, sStateList) || GCFStruct_InitListFV(&services, sClassList)) {
            trace.error(sRespCallWaitingErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                if (GCFStruct_AppendIntListFV(stateList, states[i].state)
                    || GCFStruct_AppendIntListFV(services, states[i].service)) {
                    trace.error(sRespCallWaitingErrorAppendingData);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (GCFStruct_AppendFV(gcf, stateList) || GCFStruct_AppendFV(gcf, services)) {
                    trace.error(sRespCallWaitingErrorAppendingList);
                    ok = 0;
                }
            }
        }
        if (ok) {
            if (ref)
                ok = sendResultResp(result, &gcf);
            else
                ok = sendGCF(&gcf);
        } else
            freeGCF(&gcf);
    } else
        ok = 0;
    return ok;
}

int CtemicBthsApi::respPbkGetBooks(const int *books, int count, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespPbkGetBooks);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        GCFFV *list = 0;
        if (GCFStruct_InitListFV(&list, sPhonebookList))
            trace.error(sRespPbkGetBooksErrorCannotCreateList);
        else {
            int ok = 1;
            for (int i = 0; i < count; i++) {
                if (GCFStruct_AppendIdentListFV(list, bthsEnumName(bthsPhonebookNames, books[i]))) {
                    trace.error(sRespPbkGetBooksErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                if (GCFStruct_AppendFV(gcf, list) || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
                    trace.error(sRespPbkGetBooksErrorAppendingData);
                else
                    return sendGCF(&gcf);
            }
        }
    }
    freeGCF(&gcf);
    return 0;
}
