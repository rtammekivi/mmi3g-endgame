/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "CscpObjectPushApi.h"

extern const CHBTraceInfo traceObjectPushApi __asm__("d_09d83578");
extern const char *const objectPushCtrlMessages[] __asm__("d_09a5d19c");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
unsigned hbStrlen(const char *s) __asm__("FUN_08048f00");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_0804cc08");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int StarRec_PAL_sprintf(char *dst, const char *format, ...) __asm__("FUN_0804bf58");
}
extern const char sResult[] __asm__("s_099e977c");
extern const char sParseObjectPushErrorcodeParseErrorD[] __asm__("s_099e9784");
extern const char sVcardResultTimeout[] __asm__("s_099e97c4");
extern const char sVcardResultOk[] __asm__("s_099e97dc");
extern const char sVcardResultNotSupported[] __asm__("s_099e97ec");
extern const char sVcardResultNotAllowed[] __asm__("s_099e9808");
extern const char sVcardResultParameterError[] __asm__("s_099e9824");
extern const char sVcardResultSystemError[] __asm__("s_099e9844");
extern const char sParseObjectPushErrorcodeUnkownEnumValueInS[] __asm__("s_099e9860");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessages[] __asm__("s_099e98a8");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormalRegMessage[] __asm__("s_099e98f8");
extern const char sSetEventDestination[] __asm__("s_099e9ad0");
extern const char sDestination[] __asm__("s_099e9ae8");
extern const char sSendRegisterEventNotAbleToAppendS[] __asm__("s_099e9af4");
extern const char sSendRegisterEventNotAbleToSendGCFStruct[] __asm__("s_099e9b34");
extern const char sSendRegisterEventNotAbleToFreeGCFStruct[] __asm__("s_099e9b78");
extern const char sReceiveAbort[] __asm__("s_099e9bbc");
extern const char sReceiveGetData[] __asm__("s_099e9bcc");
extern const char sBlocksize[] __asm__("s_099e9bdc");
extern const char sCodec[] __asm__("s_099e9be8");
extern const char sCodecHex[] __asm__("s_099e9bf0");
extern const char sReceiveAccept[] __asm__("s_099e9bfc");
extern const char sVcardRecvAcceptTrue[] __asm__("s_099e9c0c");
extern const char sVcardRecvAcceptFalse[] __asm__("s_099e9c24");
extern const char sAccept[] __asm__("s_099e9c3c");
extern const char sMore[] __asm__("s_099e9c44");
extern const char sVcardRecvMoreOn[] __asm__("s_099e9c4c");
extern const char sVcardRecvMoreOff[] __asm__("s_099e9c60");
extern const char sData[] __asm__("s_099e9c74");
extern const char sStatus[] __asm__("s_099e9c7c");
extern const char sVcardRecvStatusIdle[] __asm__("s_099e9c84");
extern const char sVcardRecvStatusIncomingData[] __asm__("s_099e9c9c");
extern const char sVcardRecvStatusDataAvailable[] __asm__("s_099e9cbc");
extern const char sType[] __asm__("s_099e9ce0");
extern const char sVcardObjectTypeUnknown[] __asm__("s_099e9ce8");
extern const char sVcardObjectTypeVcard[] __asm__("s_099e9d04");
extern const char sSize[] __asm__("s_099e9d1c");
extern const char sName[] __asm__("s_099e9d24");
extern const char sMapGCFMessageToApiS[] __asm__("s_099e9d2c");
extern const char sVcardRecvStatus[] __asm__("s_099e9d58");
extern const char sMapGCFMessageToApiEventIsNotSupportedS[] __asm__("s_099e9d6c");
extern const char sMapGCFMessageToApiNotKnowAddressS[] __asm__("s_099e9dac");

void CscpObjectPushApi::parseObjectPushErrorcode(GCFStruct *gcf, int *rc)
{
    register int zero __asm__("r0") = 0;
    char *result = (char *)zero;
    CHBTrace trace(&traceObjectPushApi);
    int err = GCFStruct_GetIdentifier(gcf, sResult, &result);
    if (err) {
        trace.info(sParseObjectPushErrorcodeParseErrorD, err);
        *rc = 5;
    } else if (StarRec_PAL_strcmp(sVcardResultTimeout, result) == 0) {
        *rc = 0;
    } else if (StarRec_PAL_strcmp(sVcardResultOk, result) == 0) {
        *rc = 1;
    } else if (StarRec_PAL_strcmp(sVcardResultNotSupported, result) == 0) {
        *rc = 2;
    } else if (StarRec_PAL_strcmp(sVcardResultNotAllowed, result) == 0) {
        *rc = 3;
    } else if (StarRec_PAL_strcmp(sVcardResultParameterError, result) == 0) {
        *rc = 4;
    } else if (StarRec_PAL_strcmp(sVcardResultSystemError, result) == 0) {
        *rc = 5;
    } else {
        trace.warning(sParseObjectPushErrorcodeUnkownEnumValueInS, sResult);
        *rc = 5;
    }
}

char **CscpObjectPushApi::ctrlStrings()
{
    CHBTrace trace(&traceObjectPushApi);
    int i = 0;
    if (!m_connection)
        return 0;
    if (!m_ctrlStrings) {
        m_ctrlStrings = (char **)hbMalloc(12);
        if (!m_ctrlStrings) {
            trace.error(sGetSSSRegistrationMsgNoMemoryForRegistrationMessages);
            return 0;
        }
        for (i = 0; objectPushCtrlMessages[i]; i++) {
            m_ctrlStrings[i] = (char *)hbMalloc(StarRec_PAL_strlen(name()) + StarRec_PAL_strlen(objectPushCtrlMessages[i]));
            if (m_ctrlStrings[i])
                StarRec_PAL_sprintf(m_ctrlStrings[i], objectPushCtrlMessages[i], name());
            else
                trace.error(sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormalRegMessage);
        }
        m_ctrlStrings[i] = 0;
    }
    return m_ctrlStrings;
}

void CscpObjectPushApi::sendRegisterEvent()
{
    CHBString cmd;
    CHBTrace trace(&traceObjectPushApi);
    cmd = (CHBString(*m_connection) += sSetEventDestination);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sDestination, name()))
            trace.info(sSendRegisterEventNotAbleToAppendS, sDestination);
        else if (!Ctemicscpapi::send(gcf, 0))
            trace.info(sSendRegisterEventNotAbleToSendGCFStruct);
        else if (GCFStruct_FreeGCFStruct(gcf))
            trace.info(sSendRegisterEventNotAbleToFreeGCFStruct);
    }
}

int CscpObjectPushApi::onReceiveAbort(CtemicscpCallback *cookie)
{
    int rc = 0;
    CHBString cmd;
    CHBTrace trace(&traceObjectPushApi);
    cmd = (CHBString(*m_connection) += sReceiveAbort);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (!gcf)
        rc = 1;
    else if (!Ctemicscpapi::send(gcf, cookie))
        rc = 1;
    else if (GCFStruct_FreeGCFStruct(gcf))
        rc = 1;
    return rc;
}

int CscpObjectPushApi::onReceiveGetData(CtemicscpCallback *cookie, int blocksize)
{
    int rc = 0;
    CHBString cmd;
    CHBTrace trace(&traceObjectPushApi);
    cmd = (CHBString(*m_connection) += sReceiveGetData);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (!gcf)
        rc = 1;
    else if (GCFStruct_AppendIntFV(gcf, sBlocksize, blocksize))
        rc = 1;
    else if (GCFStruct_AppendIdentFV(gcf, sCodec, sCodecHex))
        rc = 1;
    else if (!Ctemicscpapi::send(gcf, cookie))
        rc = 1;
    else if (GCFStruct_FreeGCFStruct(gcf))
        rc = 1;
    return rc;
}

int CscpObjectPushApi::onReceiveAccept(CtemicscpCallback *cookie, int accept)
{
    int rc = 0;
    CHBString cmd;
    CHBTrace trace(&traceObjectPushApi);
    cmd = (CHBString(*m_connection) += sReceiveAccept);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (!gcf)
        rc = 1;
    else if (GCFStruct_AppendIdentFV(gcf, sAccept, accept ? sVcardRecvAcceptTrue : sVcardRecvAcceptFalse))
        rc = 1;
    else if (!Ctemicscpapi::send(gcf, cookie))
        rc = 1;
    else if (GCFStruct_FreeGCFStruct(gcf))
        rc = 1;
    return rc;
}

int CscpObjectPushApi::decodeHex(const char *hex, char **data, unsigned *length)
{
    int rc = 0;
    unsigned i = 0;
    CHBTrace trace(&traceObjectPushApi);
    if (!hex) {
        rc = 1;
    } else if (!length) {
        rc = 1;
    } else if (!data) {
        rc = 1;
    } else {
        unsigned digits = hbStrlen(hex);
        unsigned size = digits / 2;
        if (!size) {
            rc = 1;
        } else {
            *data = (char *)hbMalloc(size);
            if (!*data) {
                rc = 1;
            } else {
                *length = size;
                char *p = *data;
                while (i < digits) {
                    if ((unsigned)((hex[i] & 0xdf) - 'A') <= 5) {
                        unsigned char digit = (hex[i++] & 15) + 9;
                        digit <<= 4;
                        *p = digit;
                    } else if ((unsigned char)(hex[i] - '0') <= 9) {
                        *p = ((hex[i++] & 15) << 2) << 2;
                    } else {
                        i = digits;
                        rc = 1;
                    }
                    if (rc == 0) {
                        if ((unsigned)((hex[i] & 0xdf) - 'A') <= 5) {
                            *p |= (hex[i++] & 15) + 9;
                        } else if ((unsigned char)(hex[i] - '0') <= 9) {
                            *p |= hex[i++] & 15;
                        } else {
                            i = digits;
                            rc = 1;
                        }
                        p++;
                    }
                }
            }
        }
    }
    return rc;
}

void CscpObjectPushApi::respReceiveGetData(CscpObjectPushApiListener *listener, GCFStruct *gcf,
                                           CtemicscpCallback *cookie)
{
    char *value = 0;
    char *data = 0;
    int more = 0;
    int rc = 1;
    unsigned length = 0;
    CHBTrace trace(&traceObjectPushApi);
    if (!gcf) {
        rc = 5;
    } else {
        parseObjectPushErrorcode(gcf, &rc);
        if (GCFStruct_GetIdentifier(gcf, sMore, &value) == 0) {
            if (StarRec_PAL_strcmp(sVcardRecvMoreOn, value) == 0)
                more = 1;
            else if (StarRec_PAL_strcmp(sVcardRecvMoreOff, value) != 0)
                rc = 5;
        }
        if (GCFStruct_GetString(gcf, sData, &value) == 0)
            decodeHex(value, &data, &length);
    }
    if (listener)
        listener->respReceiveGetData(rc, cookie, data, length, more);
}

void CscpObjectPushApi::eventReceiveStatus(CscpObjectPushApiListener *listener, GCFStruct *gcf,
                                           CtemicscpCallback *cookie)
{
    char *value = 0;
    int status = 0;
    int type = 0;
    int rc = 1;
    int *number = 0;
    int size = 0;
    CHBString name;
    CHBTrace trace(&traceObjectPushApi);
    if (!gcf) {
        rc = 5;
    } else {
        if (GCFStruct_GetIdentifier(gcf, sStatus, &value) == 0) {
            if (StarRec_PAL_strcmp(sVcardRecvStatusIdle, value) == 0)
                status = 0;
            else if (StarRec_PAL_strcmp(sVcardRecvStatusIncomingData, value) == 0)
                status = 1;
            else if (StarRec_PAL_strcmp(sVcardRecvStatusDataAvailable, value) == 0)
                status = 2;
            else
                rc = 5;
        }
        if (GCFStruct_GetIdentifier(gcf, sType, &value) == 0) {
            if (StarRec_PAL_strcmp(sVcardObjectTypeUnknown, value) == 0)
                type = 0;
            else if (StarRec_PAL_strcmp(sVcardObjectTypeVcard, value) == 0)
                type = 1;
            else
                rc = 5;
        }
        if (GCFStruct_GetInteger(gcf, sSize, &number) == 0)
            size = *number;
        if (GCFStruct_GetString(gcf, sName, &value) == 0)
            name += value;
    }
    if (listener)
        listener->eventReceiveStatus(rc, cookie, status, type, size, name);
}

void CscpObjectPushApi::mapGCFMessageToApi(CtemicscpapiListener *api, const CHBString &name, GCFStruct *gcf,
                                           CtemicscpCallback *cookie)
{
    CscpObjectPushApiListener *listener = 0;
    CHBTrace trace(&traceObjectPushApi);
    trace.info(sMapGCFMessageToApiS, name.c_str());
    if (api)
        listener = (CscpObjectPushApiListener *)api->listener();
    if (((listener == 0) | (gcf == 0)) == 0) {
        if (gcf->type == 2 && gcf->dest->name) {
            if (StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sReceiveAccept).c_str()) == 0)
                respReceiveAccept(listener, gcf, cookie);
            else if (StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sReceiveGetData).c_str()) == 0)
                respReceiveGetData(listener, gcf, cookie);
            else if (StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSetEventDestination).c_str()) == 0)
                respSetEventDestination(listener, gcf, cookie);
        } else if (gcf->type == 4) {
            if (StarRec_PAL_strcmp(sVcardRecvStatus, gcf->name) == 0)
                eventReceiveStatus(listener, gcf, cookie);
            else
                trace.info(sMapGCFMessageToApiEventIsNotSupportedS, gcf->name);
        } else if (gcf->type == 5) {
        } else if (gcf->type == 1 || gcf->type == 2) {
            if (gcf->dest->name && hbStrlen(gcf->dest->name))
                trace.warning(sMapGCFMessageToApiNotKnowAddressS, gcf->dest->name);
        }
    }
}
