/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 _ZN7SApiSmsC1Ev=0x08fc4080 _ZN7SApiSmsD1Ev=0x08fc40a0 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceOnSMSChangeState __asm__("d_09d78738");
extern const CHBTraceInfo traceOnSetSmsSettings __asm__("d_09d78750");
extern const CHBTraceInfo traceRespGetSmsSettings __asm__("d_09d7875c");
extern const CHBTraceInfo traceOnSetSmsc __asm__("d_09d78780");
extern const CHBTraceInfo traceRespGetSmsc __asm__("d_09d7878c");
extern const CHBTraceInfo traceRespSmsGetBufferState __asm__("d_09d78948");
extern const CHBTraceInfo traceOnSMSStore __asm__("d_09d78960");
extern const CHBTraceInfo traceOnSMSSendIndex __asm__("d_09d78984");
extern const CHBTraceInfo traceOnSMSSend __asm__("d_09d78990");
extern const CHBTraceInfo traceOnSMSReadDetails __asm__("d_09d789c0");
extern const CHBTraceInfo traceOnSMSDelete __asm__("d_09d789d8");
extern const CHBTraceInfo traceRespSmsReadStorages __asm__("d_09d789e4");
extern const CHBTraceInfo traceOnSMSShowDetails __asm__("d_09d78a14");

extern const char sResult[] __asm__("s_099627d4");
extern const char sNumber[] __asm__("s_09963b60");
extern const char sName[] __asm__("s_09963ba4");
extern const char sIndex[] __asm__("s_099646e4");
extern const char sServiceCenter[] __asm__("s_09964c68");
extern const char sStorage[] __asm__("s_09964d28");
extern const char sOnSMSShowDetailsGcfStructIsNull[] __asm__("s_09964d6c");
extern const char sOnSMSShowDetailsNotAbleToParseMessage[] __asm__("s_09964da4");
extern const char sOnSMSShowDetailsSearchForIndex[] __asm__("s_09964de4");
extern const char sOnSMSShowDetailsCallbackDoesNotWorkedCorrect[] __asm__("s_09964e08");
extern const char sStatus[] __asm__("s_09964e4c");
extern const char sOnSMSShowDetailsSearchForState[] __asm__("s_09964e54");
extern const char sOnSMSShowDetailsParamIsWrong[] __asm__("s_09964e78");
extern const char sCallbackIs0[] __asm__("s_09964ea8");
extern const char sMemIdList[] __asm__("s_09965048");
extern const char sStorageList[] __asm__("s_09965054");
extern const char sUsedList[] __asm__("s_09965064");
extern const char sTotalList[] __asm__("s_09965070");
extern const char sRespSMSReadStoragesErrorCannotCreateList[] __asm__("s_0996507c");
extern const char sRespSMSReadStoragesErrorAppendingValueToList[] __asm__("s_099650bc");
extern const char sRespSMSReadStoragesNotAbleToAppendFv[] __asm__("s_09965100");
extern const char sOnSMSDeleteGcfStructIsNull[] __asm__("s_0996513c");
extern const char sOnSMSDeleteNotAbleToParseMessage[] __asm__("s_09965170");
extern const char sOnSMSDeleteCallbackDoesNotWorkedCorrect[] __asm__("s_099651a8");
extern const char sOnSMSDeleteSearchForState[] __asm__("s_099651e8");
extern const char sOnSMSDeleteNoValidParam[] __asm__("s_09965208");
extern const char sOnSMSReadDetailsGcfStructIsNull[] __asm__("s_09965234");
extern const char sOnSMSReadDetailsNotAbleToParseMessage[] __asm__("s_0996526c");
extern const char sOnSMSReadDetailsSearchForIndex[] __asm__("s_099652ac");
extern const char sOnSMSReadDetailsCallbackDoesNotWorkedCorrect[] __asm__("s_099652d0");
extern const char sOnSMSReadDetailsSearchForState[] __asm__("s_09965314");
extern const char sOnSMSReadDetailsParamIsWrong[] __asm__("s_09965338");
extern const char sEventSmsBufferState[] __asm__("s_099653a0");
extern const char sRespSMSGetBufferStateDontGotAGcfStruct[] __asm__("s_099653bc");
extern const char sBuffer[] __asm__("s_099653fc");
extern const char sRespSMSGetBufferStateErrorAppendingData[] __asm__("s_09965404");
extern const char sEventSmsc[] __asm__("s_099654b4");
extern const char sRespGetSmscDontGotAGcfStruct[] __asm__("s_099654c4");
extern const char sType[] __asm__("s_099654fc");
extern const char sRespGetSmscErrorAppendingData[] __asm__("s_09965504");
extern const char sOnSetSmscGcfStructIsNull[] __asm__("s_09965538");
extern const char sOnSetSmscNotAbleToParseMessage[] __asm__("s_09965568");
extern const char sOnSetSmscCallbackDoesNotWorkedCorrect[] __asm__("s_099655a0");
extern const char sEventSmssettings[] __asm__("s_099655e0");
extern const char sPeriode[] __asm__("s_099655f4");
extern const char sReport[] __asm__("s_099655fc");
extern const char sStore[] __asm__("s_09965604");
extern const char sOnSetSmsSettingsGcfStructIsNull[] __asm__("s_0996560c");
extern const char sOnSetSmsSettingsNotAbleToParseMessage[] __asm__("s_09965644");
extern const char sOnSetSmsSettingsCallbackDoesNotWorkedCorrect[] __asm__("s_09965684");
extern const char sOnSMSChangeStateGcfStructIsNull[] __asm__("s_099656c8");
extern const char sOnSMSChangeStateNotAbleToParseMessage[] __asm__("s_09965700");
extern const char sOnSMSChangeStateParamIsWrong[] __asm__("s_09965740");
extern const char sOnSMSChangeStateSearchForIndex[] __asm__("s_09965770");
extern const char sOnSMSChangeStateCallbackDoesNotWorkedCorrect[] __asm__("s_09965794");
extern const char sOnSMSSendGcfStructIsNull[] __asm__("s_099657d8");
extern const char sPdu[] __asm__("d_09965808");
extern const char sOnSMSSendCallbackDoesNotWorkedCorrect[] __asm__("s_0996580c");
extern const char sTimestamp[] __asm__("s_09965848");
extern const char sTimezone[] __asm__("s_09965854");
extern const char sText[] __asm__("s_09965860");
extern const char sOnSMSSendNotAbleToParseMessage[] __asm__("s_09965868");
extern const char sOnSMSStoreGcfStructIsNull[] __asm__("s_099658dc");
extern const char sOnSMSStoreNotAbleToGetSmsPdu[] __asm__("s_0996590c");
extern const char sOnSMSStoreNotAbleToGetSmsStatus[] __asm__("s_09965940");
extern const char sOnSMSStoreCallbackDoesNotWorkedCorrect[] __asm__("s_09965978");

int CtemicBthsApi::respSmsReadStorages(unsigned count, const SApiSmsStorage *list, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespSmsReadStorages);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        GCFFV *memIds = 0;
        GCFFV *storages = 0;
        GCFFV *used = 0;
        GCFFV *totals = 0;
        if (GCFStruct_InitListFV(&memIds, sMemIdList) || GCFStruct_InitListFV(&storages, sStorageList)
            || GCFStruct_InitListFV(&used, sUsedList) || GCFStruct_InitListFV(&totals, sTotalList)) {
            trace.error(sRespSMSReadStoragesErrorCannotCreateList);
            ok = 0;
        } else {
            for (unsigned i = 0; i < count; i++) {
                const SApiSmsStorage &storage = list[i];
                if (GCFStruct_AppendIntListFV(used, storage.used)
                    || GCFStruct_AppendIntListFV(totals, storage.total)
                    || GCFStruct_AppendIdentListFV(memIds, bthsEnumName(bthsSmsMemoryNames, storage.memId))
                    || GCFStruct_AppendIdentListFV(storages, bthsEnumName(bthsSmsStorageNames, storage.storage))) {
                    trace.error(sRespSMSReadStoragesErrorAppendingValueToList);
                    ok = 0;
                    break;
                }
            }
        }
        if (!ok || GCFStruct_AppendFV(gcf, used) || GCFStruct_AppendFV(gcf, totals)
            || GCFStruct_AppendFV(gcf, memIds) || GCFStruct_AppendFV(gcf, storages)) {
            trace.error(sRespSMSReadStoragesNotAbleToAppendFv);
            ok = 0;
        } else
            return sendResultResp(result, &gcf);
    }
    freeGCF(&gcf);
    return ok;
}

void CtemicBthsApi::onSMSShowDetails(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSMSShowDetails);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSShowDetailsGcfStructIsNull);
        else {
            int index = 0;
            char *storage = 0;
            char *status = 0;
            if (GCFStruct_GetIdentifier(gcf, sStorage, &storage))
                trace.error(sOnSMSShowDetailsNotAbleToParseMessage);
            if (!getIntValue(gcf, sIndex, &index)) {
                trace.info(sOnSMSShowDetailsSearchForIndex);
                if (callback->onSMSReadDetails(index, 0, bthsEnumValue(bthsSmsStorageNames, storage),
                                               new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSShowDetailsCallbackDoesNotWorkedCorrect);
            } else if (!GCFStruct_GetIdentifier(gcf, sStatus, &status)) {
                trace.info(sOnSMSShowDetailsSearchForState);
                if (callback->onSMSReadDetailsByStatus(bthsEnumValue(bthsSmsStatusNames, status), 0,
                                                       bthsEnumValue(bthsSmsStorageNames, storage), new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSShowDetailsCallbackDoesNotWorkedCorrect);
            } else
                trace.error(sOnSMSShowDetailsParamIsWrong);
        }
    } else
        trace.error(sCallbackIs0);
}

void CtemicBthsApi::onSMSReadDetails(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSMSReadDetails);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSReadDetailsGcfStructIsNull);
        else {
            int index = 0;
            char *storage = 0;
            char *status = 0;
            if (GCFStruct_GetIdentifier(gcf, sStorage, &storage))
                trace.error(sOnSMSReadDetailsNotAbleToParseMessage);
            else if (!getIntValue(gcf, sIndex, &index)) {
                trace.info(sOnSMSReadDetailsSearchForIndex);
                if (callback->onSMSReadDetails(index, 1, bthsEnumValue(bthsSmsStorageNames, storage),
                                               new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSReadDetailsCallbackDoesNotWorkedCorrect);
            } else if (!GCFStruct_GetIdentifier(gcf, sStatus, &status)) {
                trace.info(sOnSMSReadDetailsSearchForState);
                if (callback->onSMSReadDetailsByStatus(bthsEnumValue(bthsSmsStatusNames, status), 1,
                                                       bthsEnumValue(bthsSmsStorageNames, storage), new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSReadDetailsCallbackDoesNotWorkedCorrect);
            } else
                trace.error(sOnSMSReadDetailsParamIsWrong);
        }
    }
}

void CtemicBthsApi::onSMSDelete(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSMSDelete);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSDeleteGcfStructIsNull);
        else {
            int index = 0;
            char *storage = 0;
            char *status = 0;
            if (GCFStruct_GetIdentifier(gcf, sStorage, &storage))
                trace.error(sOnSMSDeleteNotAbleToParseMessage);
            else if (!getIntValue(gcf, sIndex, &index)) {
                if (callback->onSMSDelete(index, bthsEnumValue(bthsSmsStorageNames, storage),
                                          new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSDeleteCallbackDoesNotWorkedCorrect);
            } else if (!GCFStruct_GetIdentifier(gcf, sStatus, &status)) {
                trace.info(sOnSMSDeleteSearchForState);
                if (callback->onSMSDeleteByStatus(bthsEnumValue(bthsSmsStatusNames, status),
                                                  bthsEnumValue(bthsSmsStorageNames, storage), new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSShowDetailsCallbackDoesNotWorkedCorrect);
            } else
                trace.error(sOnSMSDeleteNoValidParam);
        }
    }
}

int CtemicBthsApi::respSmsGetBufferState(int state, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    CHBTrace trace(&traceRespSmsGetBufferState);
    GCFStruct *gcf = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventSmsBufferState);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespSMSGetBufferStateDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIdentFV(gcf, sBuffer, bthsEnumName(bthsSmsBufferNames, state))) {
            trace.error(sRespSMSGetBufferStateErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespSMSGetBufferStateErrorAppendingData);
                    ok = 0;
                }
            }
        }
        if (ok)
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return ok;
}

int CtemicBthsApi::respGetSmsc(const CHBString &number, int type, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespGetSmsc);
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventSmsc);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespGetSmscDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendStringFV(gcf, sNumber, number.c_str()) || GCFStruct_AppendIntFV(gcf, sType, type)) {
            trace.error(sRespGetSmscErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespGetSmscErrorAppendingData);
                    ok = 0;
                }
            }
        }
        if (ok)
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respGetSmsSettings(int period, int report, int store, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    CHBTrace trace(&traceRespGetSmsSettings);
    GCFStruct *gcf = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventSmssettings);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespGetSmscDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIntFV(gcf, sPeriode, period) || GCFStruct_AppendIntFV(gcf, sReport, report)
            || GCFStruct_AppendIntFV(gcf, sStore, store)) {
            trace.error(sRespGetSmscErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespGetSmscErrorAppendingData);
                    ok = 0;
                }
            }
        }
        if (ok)
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::onSetSmsc(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSetSmsc);
    if (callback) {
        if (!gcf)
            trace.error(sOnSetSmscGcfStructIsNull);
        else {
            char *number = 0;
            int *type = 0;
            if (GCFStruct_GetString(gcf, sNumber, &number) || GCFStruct_GetInteger(gcf, sType, &type))
                trace.error(sOnSetSmscNotAbleToParseMessage);
            else if (callback->onSetSmsc(number, *type, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnSetSmscCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onSetSmsSettings(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSetSmsSettings);
    if (callback) {
        if (!gcf)
            trace.error(sOnSetSmsSettingsGcfStructIsNull);
        else {
            int *period = 0;
            int *report = 0;
            int *store = 0;
            if (GCFStruct_GetInteger(gcf, sPeriode, &period) || GCFStruct_GetInteger(gcf, sReport, &report)
                || GCFStruct_GetInteger(gcf, sStore, &store))
                trace.error(sOnSetSmsSettingsNotAbleToParseMessage);
            else if (callback->onSetSmsSettings(*period, *report, *store, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnSetSmsSettingsCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onSMSSendIndex(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSMSSendIndex);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSSendGcfStructIsNull);
        else {
            int *index = 0;
            if (GCFStruct_GetInteger(gcf, sIndex, &index))
                trace.error(sOnSMSSendNotAbleToParseMessage);
            else if (callback->onSMSSend(*index, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnSMSSendCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onSMSChangeState(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSMSChangeState);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSChangeStateGcfStructIsNull);
        else {
            int index = 0;
            char *storage = 0;
            char *status = 0;
            if (GCFStruct_GetIdentifier(gcf, sStorage, &storage))
                trace.error(sOnSMSChangeStateNotAbleToParseMessage);
            else if (getIntValue(gcf, sIndex, &index) || GCFStruct_GetIdentifier(gcf, sStatus, &status))
                trace.error(sOnSMSChangeStateParamIsWrong);
            else {
                trace.info(sOnSMSChangeStateSearchForIndex);
                if (callback->onSMSChangeState(index, bthsEnumValue(bthsSmsStorageNames, storage),
                                               bthsEnumValue(bthsSmsStatusNames, status),
                                               new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSChangeStateCallbackDoesNotWorkedCorrect);
            }
        }
    }
}

void CtemicBthsApi::onSMSSend(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnSMSSend);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSSendGcfStructIsNull);
        else {
            char *pduText = 0;
            if (!GCFStruct_GetString(gcf, sPdu, &pduText)) {
                CHBString pdu(pduText);
                if (callback->onSMSSend(pdu, new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSSendCallbackDoesNotWorkedCorrect);
            } else {
                char *serviceCenter = 0;
                char *timestamp = 0;
                int *timezone = 0;
                char *name = 0;
                char *number = 0;
                char *text = 0;
                if (GCFStruct_GetString(gcf, sServiceCenter, &serviceCenter)
                    || GCFStruct_GetString(gcf, sTimestamp, &timestamp)
                    || GCFStruct_GetInteger(gcf, sTimezone, &timezone) || GCFStruct_GetString(gcf, sName, &name)
                    || GCFStruct_GetString(gcf, sNumber, &number) || GCFStruct_GetString(gcf, sText, &text))
                    trace.error(sOnSMSSendNotAbleToParseMessage);
                else {
                    SApiSms sms;
                    sms.serviceCenter = serviceCenter;
                    sms.timestamp = timestamp;
                    sms.timezone = *timezone;
                    sms.name = name;
                    sms.number = number;
                    sms.text = text;
                    if (callback->onSMSSend(sms, new CtemicGcfRef(gcf)) != 1)
                        trace.error(sOnSMSSendCallbackDoesNotWorkedCorrect);
                }
            }
        }
    }
}

void CtemicBthsApi::onSMSStore(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    char *status = 0;
    CHBTrace trace(&traceOnSMSStore);
    if (callback) {
        if (!gcf)
            trace.error(sOnSMSStoreGcfStructIsNull);
        else {
            char *pduText = 0;
            if (GCFStruct_GetString(gcf, sPdu, &pduText))
                trace.error(sOnSMSStoreNotAbleToGetSmsPdu);
            else if (GCFStruct_GetIdentifier(gcf, sStatus, &status))
                trace.error(sOnSMSStoreNotAbleToGetSmsStatus);
            else {
                CHBString pdu(pduText);
                if (callback->onSMSStore(pdu, bthsEnumValue(bthsSmsStatusNames, status), new CtemicGcfRef(gcf)) != 1)
                    trace.error(sOnSMSStoreCallbackDoesNotWorkedCorrect);
            }
        }
    }
}
