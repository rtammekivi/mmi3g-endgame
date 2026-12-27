/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN13CBthsApiReplyC1EP9GCFStruct=0x08fd14c4 */

#include "CtemicBthsApiState.h"
#include "CHBTrace.h"

struct CEnumName {
    int value;
    const char *name;
};

extern "C" int compareString(const char *a, const char *b) __asm__("FUN_0804b60c");
int enumValue(const CEnumName *entry, const char *name) __asm__("FUN_08fbd900");
const char *enumName(const CEnumName *entry, int value) __asm__("FUN_08fbd94c");
int createStruct(const char *destination, const char *name, GCFStruct **gcf) __asm__("FUN_0804c63c");
int createResponseStruct(GCFStruct *request, GCFStruct **response) __asm__("FUN_0804c508");
extern const char *const resultNames[] __asm__("d_09a5cb10");
extern const CEnumName lockCodeTypes[] __asm__("d_0996dc84");
extern const CEnumName softwareStates[] __asm__("d_0996dda4");
extern const CHBTraceInfo traceSendGCF __asm__("d_09d78d74");
extern const CHBTraceInfo traceGetErrorCode __asm__("d_09d78d5c");
extern const CHBTraceInfo traceSendGetRegisterCall __asm__("d_09d78da4");
extern const CHBTraceInfo traceSendHuVersion __asm__("d_09d78d98");
extern const CHBTraceInfo traceSendResultResp __asm__("d_09d78804");
extern const CHBTraceInfo tracePhoneEnable __asm__("d_09d78d50");
extern const CHBTraceInfo traceRespLockState __asm__("d_09d78bac");
extern const CHBTraceInfo tracePing __asm__("d_09d787e0");
extern const CHBTraceInfo traceRespAvailable __asm__("d_09d787c8");
extern const CHBTraceInfo traceEventAvailable __asm__("d_09d787bc");
extern const CHBTraceInfo traceSwdlFinished __asm__("d_09d787b0");
extern const CHBTraceInfo traceSwdlProgress __asm__("d_09d787a4");
extern const CHBTraceInfo traceReadIMEI __asm__("d_09d78894");
extern const CHBTraceInfo traceGetCallid __asm__("d_09d78d8c");
extern const char msgSendNoStruct[] __asm__("s_099626c0");
extern const char msgSendFailed[] __asm__("s_099626e8");
extern const char msgSendNotFreed[] __asm__("s_09962724");
extern const char msgErrorNoStruct[] __asm__("s_09962794");
extern const char nameResult[] __asm__("s_099627d4");
extern const char msgErrorParser[] __asm__("s_099627dc");
extern const char msgResultCode[] __asm__("s_09962808");
extern const char nameSetEventDestination[] __asm__("s_09962838");
extern const char msgRegisterNoStruct[] __asm__("s_09962850");
extern const char nameDestination[] __asm__("s_09962890");
extern const char msgRegisterAppend[] __asm__("s_0996289c");
extern const char msgVersionNull[] __asm__("s_099628e4");
extern const char nameMainunitVersion[] __asm__("s_09962918");
extern const char msgVersionNoStruct[] __asm__("s_09962934");
extern const char nameVersion[] __asm__("s_09962970");
extern const char msgVersionAppend[] __asm__("s_09962978");
extern const char msgFreeNoStruct[] __asm__("s_099629bc");
extern const char msgResultNoStruct[] __asm__("s_099629e4");
extern const char msgResultAppend[] __asm__("s_09962a1c");
extern const char msgEnableNoStruct[] __asm__("s_09962a54");
extern const char nameLockCodeType[] __asm__("s_09962a88");
extern const char msgEnableParser[] __asm__("s_09962a98");
extern const char nameLockCode[] __asm__("s_09962ad4");
extern const char msgEnableCallback[] __asm__("s_09962ae0");
extern const char nameLockState[] __asm__("s_09962b64");
extern const char lockStateUnlocked[] __asm__("s_09962b70");
extern const char lockStatePin[] __asm__("s_09962b84");
extern const char lockStatePin2[] __asm__("s_09962b94");
extern const char lockStatePuk[] __asm__("s_09962ba4");
extern const char lockStatePuk2[] __asm__("s_09962bb4");
extern const char lockStatePukBlocked[] __asm__("s_09962bc4");
extern const char lockStatePuk2Blocked[] __asm__("s_09962bdc");
extern const char lockStateNoSim[] __asm__("s_09962bf4");
extern const char lockStateInProcess[] __asm__("s_09962c08");
extern const char lockStateSimInProcess[] __asm__("s_09962c20");
extern const char lockStateUndefined[] __asm__("s_09962c3c");
extern const char msgLockStateAppend[] __asm__("s_09962c50");
extern const char msgPingNoStruct[] __asm__("s_09962ccc");
extern const char nameValue[] __asm__("s_09962cf8");
extern const char msgPingParser[] __asm__("s_09962d00");
extern const char msgPingCallback[] __asm__("s_09962d30");
extern const char msgRespNoCallback[] __asm__("s_09962d9c");
extern const char msgRespNoStruct[] __asm__("s_09962dd4");
extern const char nameAvailable[] __asm__("s_09962e10");
extern const char msgRespParser[] __asm__("s_09962e1c");
extern const char msgRespAvailable[] __asm__("s_09962e5c");
extern const char msgRespVersion[] __asm__("s_09962eb8");
extern const char msgRespMode[] __asm__("s_09962f20");
extern const char msgEventNoCallback[] __asm__("s_09962f8c");
extern const char msgEventNoStruct[] __asm__("s_09962fc8");
extern const char msgEventParser[] __asm__("s_09963004");
extern const char msgEventAvailable[] __asm__("s_09963048");
extern const char msgEventVersion[] __asm__("s_099630a8");
extern const char msgEventMode[] __asm__("s_09963110");
extern const char msgFinishedNoStruct[] __asm__("s_0996317c");
extern const char msgProgressNoStruct[] __asm__("s_099631b8");
extern const char namePercent[] __asm__("s_099631f4");
extern const char msgProgressParameter[] __asm__("s_099631fc");
extern const char nameState[] __asm__("s_09963230");
extern const char msgEventIMEI[] __asm__("s_099634c0");
extern const char nameEventIMEI[] __asm__("s_099634dc");
extern const char msgReadIMEI[] __asm__("s_099634ec");
extern const char nameIMEI[] __asm__("s_09963510");
extern const char msgIMEIAppend[] __asm__("s_09963518");
extern const char msgIMEIResult[] __asm__("s_0996354c");
extern const char sGetCallidNoCallid[] __asm__("s_099625ac");
extern const char sGetCallidGcfStructIsNull[] __asm__("s_099625dc");
extern const char sCallId[] __asm__("s_09962618");
extern const char sGetCallidNotAbleToGetValue[] __asm__("s_09962620");

int CtemicBthsApi::dial(const CHBString &number, int type)
{
    return request86(number, type, 1, 0);
}

int enumValue(const CEnumName *entry, const char *name)
{
    if (((entry == 0) | (name == 0)) != 0)
        return 0;
    for (; entry->name; entry++) {
        if (compareString(entry->name, name) == 0)
            break;
    }
    return entry->value;
}

const char *enumName(const CEnumName *entry, int value)
{
    if (entry == 0)
        return 0;
    for (; entry->name; entry++) {
        if (entry->value == value)
            break;
    }
    return entry->name;
}

GCFStruct *CtemicBthsApi::createEvent(const char *destination, const char *name)
{
    GCFStruct *gcf = 0;
    if (createStruct(m_connectionType.c_str(), name, &gcf) && gcf) {
        GCFStruct_FreeGCFStruct(gcf);
        gcf = 0;
    }
    return gcf;
}

int CtemicBthsApi::sendGCF(GCFStruct **gcf)
{
    int result = 1;
    CHBTrace trace(&traceSendGCF);
    if (gcf == 0 || *gcf == 0) {
        trace.error(msgSendNoStruct);
        return 0;
    }
    if (send(*gcf, 0) == 0) {
        trace.error(msgSendFailed);
        result = 0;
    }
    if (GCFStruct_FreeGCFStruct(*gcf)) {
        trace.error(msgSendNotFreed);
        result = 0;
    }
    *gcf = 0;
    return result;
}

int CtemicBthsApi::getErrorCode(GCFStruct *gcf)
{
    int code = 1;
    char *text = 0;
    CHBTrace trace(&traceGetErrorCode);
    if (gcf == 0) {
        trace.error(msgErrorNoStruct);
        code = 5;
    } else if (GCFStruct_GetIdentifier(gcf, nameResult, &text)) {
        trace.error(msgErrorParser);
        code = 5;
    } else {
        for (int i = 0; i <= 16; i++) {
            if (compareString(resultNames[i], text) == 0) {
                code = i;
                break;
            }
        }
    }
    if (code != 1 && text)
        trace.error(msgResultCode, text);
    return code;
}

int CtemicBthsApi::getCallid(unsigned *callid, GCFStruct *gcf)
{
    int result = 1;
    register int zero __asm__("r0") = 0;
    int *value = (int *)zero;
    CHBTrace trace(&traceGetCallid);
    if (!callid) {
        trace.error(sGetCallidNoCallid);
        result = 0;
    } else if (!gcf) {
        trace.error(sGetCallidGcfStructIsNull);
        result = 0;
        *callid = 0xffff;
    } else if (GCFStruct_GetInteger(gcf, sCallId, &value)) {
        trace.error(sGetCallidNotAbleToGetValue);
        result = 0;
        *callid = 0xffff;
    } else {
        *callid = *value;
    }
    return result;
}

int CtemicBthsApi::getInteger(GCFStruct *gcf, const char *name, int *value)
{
    int *found = 0;
    int result = GCFStruct_GetInteger(gcf, name, &found);
    if (result == 0)
        *value = *found;
    return result;
}

void CtemicBthsApi::sendGetRegisterCall()
{
    GCFStruct *gcf = createEvent(m_serviceName.c_str(), nameSetEventDestination);
    CHBTrace trace(&traceSendGetRegisterCall);
    if (gcf == 0)
        trace.error(msgRegisterNoStruct);
    else if (GCFStruct_AppendStringFV(gcf, nameDestination, getServiceName()))
        trace.error(msgRegisterAppend);
    else
        sendGCF(&gcf);
    freeGCF(&gcf);
}

void CtemicBthsApi::sendHuVersion(const char *version)
{
    CHBTrace trace(&traceSendHuVersion);
    if (version == 0) {
        trace.error(msgVersionNull);
    } else {
        GCFStruct *gcf = createEvent(m_serviceName.c_str(), nameMainunitVersion);
        if (gcf == 0)
            trace.error(msgVersionNoStruct);
        else if (GCFStruct_AppendStringFV(gcf, nameVersion, version))
            trace.error(msgVersionAppend);
        else
            sendGCF(&gcf);
        freeGCF(&gcf);
    }
}

int CtemicBthsApi::sendResultResp(int result, GCFStruct **request)
{
    GCFStruct *response = 0;
    CHBTrace trace(&traceSendResultResp);
    if (request == 0 || *request == 0) {
        trace.error(msgFreeNoStruct);
        return 0;
    }
    if ((*request)->type == 1)
        createResponseStruct(*request, &response);
    else
        response = *request;
    if (response == 0) {
        trace.error(msgResultNoStruct);
    } else if (GCFStruct_AppendIdentFV(response, nameResult, resultNames[result]) == 0) {
        if ((*request)->type == 1)
            return sendGCF(&response);
        return sendGCF(request);
    } else {
        trace.error(msgResultAppend);
        if ((*request)->type == 1)
            freeGCF(&response);
        else
            freeGCF(request);
    }
    return 0;
}

int CtemicBthsApi::sendResultResp(int result, int request)
{
    GCFStruct *response = 0;
    CHBTrace trace(&traceSendResultResp);
    response = createResponse(request);
    if (response == 0) {
        trace.error(msgResultNoStruct);
    } else if (GCFStruct_AppendIdentFV(response, nameResult, resultNames[result]) == 0) {
        return sendGCF(&response);
    } else {
        trace.error(msgResultAppend);
        freeGCF(&response);
    }
    return 0;
}

void CtemicBthsApi::onUnlock(CBthsApiCallback *callback, GCFStruct *gcf)
{
    CHBTrace trace(&tracePhoneEnable);
    if (callback) {
        if (gcf == 0) {
            trace.error(msgEnableNoStruct);
        } else {
            char *text = 0;
            if (GCFStruct_GetIdentifier(gcf, nameLockCodeType, &text)) {
                trace.error(msgEnableParser);
            } else {
                int type = enumValue(lockCodeTypes, text);
                text = 0;
                if (GCFStruct_GetString(gcf, nameLockCode, &text))
                    trace.error(msgEnableParser);
                else {
                    int failed = callback->onUnlock(type, CHBString(text), new CBthsApiReply(gcf)) ^ 1;
                    if (failed)
                        trace.error(msgEnableCallback);
                }
            }
        }
    }
}

int CtemicBthsApi::respLockState(unsigned state, int result, int request)
{
    GCFStruct *response = 0;
    CHBTrace trace(&traceRespLockState);
    response = createResponse(request);
    if (response) {
        int failed = 1;
        switch (state) {
        case 0:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStateUnlocked);
            break;
        case 1:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStatePin);
            break;
        case 2:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStatePin2);
            break;
        case 3:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStatePuk);
            break;
        case 4:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStatePuk2);
            break;
        case 5:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStatePukBlocked);
            break;
        case 6:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStatePuk2Blocked);
            break;
        case 8:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStateNoSim);
            break;
        case 11:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStateInProcess);
            break;
        case 15:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStateSimInProcess);
            break;
        case 7:
        case 9:
        case 10:
        case 18:
            failed = GCFStruct_AppendIdentFV(response, nameLockState, lockStateUndefined);
            break;
        }
        if (failed || GCFStruct_AppendIdentFV(response, nameResult, resultNames[result])) {
            trace.error(msgLockStateAppend);
        } else {
            return sendGCF(&response);
        }
    }
    freeGCF(&response);
    return 0;
}

void CtemicBthsApi::onPing(CBthsApiCallback *callback, GCFStruct *gcf)
{
    int *value = 0;
    CHBTrace trace(&tracePing);
    if (callback) {
        if (gcf == 0)
            trace.error(msgPingNoStruct);
        else if (GCFStruct_GetInteger(gcf, nameValue, &value))
            trace.error(msgPingParser);
        else if (callback->onPing(*value, new CBthsApiReply(gcf)) != 1)
            trace.error(msgPingCallback);
    }
}

void CtemicBthsApi::onGetAvailable(CBthsApiCallback *callback, GCFStruct *gcf, int context)
{
    CHBTrace trace(&traceRespAvailable);
    int *value = 0;
    int version = 0;
    if (callback == 0) {
        trace.error(msgRespNoCallback);
    } else if (gcf == 0) {
        trace.error(msgRespNoStruct);
    } else if (GCFStruct_GetInteger(gcf, nameAvailable, &value)) {
        trace.error(msgRespParser);
    } else {
    int mode = 0;
    if (*value == 1)
        mode = 1;
    else if (*value == 2)
        mode = 2;
    getInteger(gcf, nameVersion, &version);
    trace.info(msgRespAvailable);
    callback->onAvailable(mode == 1);
    trace.info(msgRespVersion);
    callback->onAvailable(mode == 1, version);
    trace.info(msgRespMode);
    callback->onAvailable(mode != 0, mode, version);
    }
}

void CtemicBthsApi::onEventAvailable(CBthsApiCallback *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceEventAvailable);
    int *value = 0;
    int version = 0;
    if (callback == 0) {
        trace.error(msgEventNoCallback);
    } else if (gcf == 0) {
        trace.error(msgEventNoStruct);
    } else if (GCFStruct_GetInteger(gcf, nameAvailable, &value)) {
        trace.error(msgEventParser);
    } else {
    int mode = 0;
    if (*value == 1)
        mode = 1;
    else if (*value == 2)
        mode = 2;
    getInteger(gcf, nameVersion, &version);
    trace.info(msgEventAvailable);
    callback->onAvailable(mode == 1);
    trace.info(msgEventVersion);
    callback->onAvailable(mode == 1, version);
    trace.info(msgEventMode);
    callback->onAvailable(mode != 0, mode, version);
    }
}

void CtemicBthsApi::onEventSwdlFinished(CBthsApiCallback *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceSwdlFinished);
    if (callback) {
        if (gcf == 0)
            trace.error(msgFinishedNoStruct);
    }
}

void CtemicBthsApi::onEventSwdlprogress(CBthsApiCallback *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceSwdlProgress);
    int percent = 0;
    char *text = 0;
    int state = 0;
    if (callback) {
        if (gcf == 0) {
            trace.error(msgProgressNoStruct);
        } else if (getInteger(gcf, namePercent, &percent)) {
            trace.error(msgProgressParameter);
        } else {
            if (GCFStruct_GetString(gcf, nameState, &text) == 0)
                state = enumValue(softwareStates, text);
            callback->onSoftwareProgress(percent, state);
        }
    }
}

int CtemicBthsApi::respReadIMEI(const char *imei, int result, int request)
{
    int sent = 1;
    CHBTrace trace(&traceReadIMEI);
    GCFStruct *gcf = 0;
    if (request == 0) {
        trace.info(msgEventIMEI);
        gcf = createEvent(m_serviceName.c_str(), nameEventIMEI);
    } else {
        gcf = createResponse(request);
    }
    if (gcf) {
        trace.info(msgReadIMEI, imei);
        if (GCFStruct_AppendStringFV(gcf, nameIMEI, imei)) {
            trace.error(msgIMEIAppend);
            sent = 0;
        }
        if (request) {
            if (sent && GCFStruct_AppendIdentFV(gcf, nameResult, resultNames[result])) {
                trace.error(msgIMEIResult);
                sent = 0;
            }
        }
        if (sent)
            sent = sendGCF(&gcf);
        else
            freeGCF(&gcf);
    }
    return sent;
}
