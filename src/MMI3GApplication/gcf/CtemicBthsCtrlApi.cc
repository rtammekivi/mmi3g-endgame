/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN12CtemicscpapiC2EPKc=0x089eab48 _ZN12CtemicscpapiD2Ev=0x089ec67c _ZN14CtemicscpMutexC1Eii=0x08084800 _ZN14CtemicscpMutexD1Ev=0x08084844 _ZTV17CtemicBthsCtrlApi=0x0996ddcc _ZN17CtemicBthsCtrlApiC1EPKcS1_S1_=0x08fd04e4 _ZN17CtemicBthsCtrlApiD1Ev=0x08fd05f4 _ZN17CtemicBthsCtrlApiD0Ev=0x08fd06c4 */
#include "CtemicBthsCtrlApi.h"

extern const CHBTraceInfo traceGetBthsList __asm__("d_09d78df8");
extern const CHBTraceInfo traceParseBthsList __asm__("d_09d78e04");
extern const CHBTraceInfo traceSendHuVersion __asm__("d_09d78e10");
extern const CHBTraceInfo traceRequestInstances __asm__("d_09d78e1c");
extern const CHBTraceInfo traceMapGCFMessageToApi __asm__("d_09d78e28");
extern const CHBTraceInfo traceSendGCF __asm__("d_09d78e40");
extern const CHBTraceInfo traceCtemicBthsCtrlApi __asm__("d_09d78e4c");

extern const char sCtemicBthsCtrlApiCpp[] __asm__("s_0996dea0");
extern const char sConnectionNameOrDescriptionNotAvailable[] __asm__("s_0996deb8");
extern const char sCreateCtemicBthsCtrlApiThreadServiceNameConnectionType[] __asm__("s_0996def8");
extern const char sGetBthsListListIsNotAvailableBecauseService[] __asm__("s_0996df44");
extern const char sGetBthsListListIsNotAvaiableButSerivce[] __asm__("s_0996dfa0");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessages[] __asm__("s_0996dff4");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormal[] __asm__("s_0996e044");
extern const char sSendGCFNoGcfString[] __asm__("s_0996e0a8");
extern const char sSendGCFErrorExecutingExecuteSSSCall[] __asm__("s_0996e0d4");
extern const char sSendGCFNotAbleToFreeGcfStruct[] __asm__("s_0996e114");
extern const char sMapGCFMessageToApi[] __asm__("s_0996e18c");
extern const char sMapGCFMessageToApiGcfStructIsNull[] __asm__("s_0996e1b8");
extern const char sMapGCFMessageToApiNullPointerAddress[] __asm__("s_0996e1f4");
extern const char sMapGCFMessageToApiEmptyAddress[] __asm__("s_0996e234");
extern const char sRcCtrlGetRemoteCtrls[] __asm__("s_0996e26c");
extern const char sMapGCFMessageToApiBthsListIsAlreadyFilledIgnoredMessage[] __asm__("s_0996e284");
extern const char sMapGCFMessageToApiFillTable[] __asm__("s_0996e2dc");
extern const char sMapGCFMessageToApiThereHaveBeenDifferentCallsFor[] __asm__("s_0996e310");
extern const char sData[] __asm__("s_0996e36c");
extern const char sError[] __asm__("s_0996e374");
extern const char sSendDataErrorNone[] __asm__("s_0996e37c");
extern const char sMapGCFMessageToApiErrorSendingMessage[] __asm__("s_0996e394");
extern const char sRequestInstancesNotAbleToSendMessage[] __asm__("s_0996e3d8");
extern const char sRequestInstancesNotAbleToFreeGCFStruct[] __asm__("s_0996e418");
extern const char sRequestInstancesGetNoGcfStruct[] __asm__("s_0996e45c");
extern const char sSendHuVersionVersionInNull[] __asm__("s_0996e494");
extern const char sRcCtrl[] __asm__("s_0996e4c8");
extern const char sEventMainunitVersion[] __asm__("s_0996e4d0");
extern const char sSendHuVersionDontGotAGcfStruct[] __asm__("s_0996e4ec");
extern const char sVersion[] __asm__("s_0996e528");
extern const char sSendHuVersionNotAbleToAddSequenceString[] __asm__("s_0996e530");
extern const char sParseBthsListParseList[] __asm__("s_0996e574");
extern const char sParseBthsListGcfMsgIsNullOrU32length[] __asm__("s_0996e5a4");
extern const char sResult[] __asm__("s_0996e5ec");
extern const char sRcCtrlOk[] __asm__("s_0996e5f4");
extern const char sParseBthsListError[] __asm__("s_0996e600");
extern const char sParseBthsListNotAbleToParseForI[] __asm__("s_0996e630");
extern const char sParseBthsListResultOk[] __asm__("s_0996e674");
extern const char sRemotectrlName[] __asm__("s_0996e6a4");
extern const char sParseBthsListOneListIsNull[] __asm__("s_0996e6b4");
extern const char sParseBthsListNotAbleToParsePNameListFor[] __asm__("s_0996e6ec");
extern const char sParseBthsListWrongType[] __asm__("s_0996e73c");
extern const char sParseBthsListReturnListIsNull[] __asm__("s_0996e76c");
extern const char sParseBthsListPNameListD[] __asm__("s_0996e7a4");
extern const char sText[] __asm__("d_0996e7d4");
extern const char sText2[] __asm__("d_0996e7d8");
extern const char sParseBthsListNoMemoryFoCBthsName[] __asm__("s_0996e7dc");
extern const char sParseBthsListPNameListElementIsFromWrongType[] __asm__("s_0996e818");

CtemicBthsCtrlApi::CtemicBthsCtrlApi(const char *threadName, const char *serviceName, const char *connectionType)
    : Ctemicscpapi(threadName), m_registrationMsgs(0), m_list(0), m_mutex(1, 0), m_count(0), m_registered(0)
{
    CHBTrace trace(&traceCtemicBthsCtrlApi);
    if ((!serviceName && (hbAssert(63, sCtemicBthsCtrlApiCpp), true))
        || (!connectionType && (hbAssert(64, sCtemicBthsCtrlApiCpp), true)))
        hbFatal(66, sCtemicBthsCtrlApiCpp, sConnectionNameOrDescriptionNotAvailable);
    else {
        trace.info(sCreateCtemicBthsCtrlApiThreadServiceNameConnectionType, threadName, serviceName,
                   connectionType);
        m_service = serviceName;
        setConnectionType(connectionType);
    }
}

CtemicBthsCtrlApi::~CtemicBthsCtrlApi()
{
    close();
    m_mutex.lock(-1);
    if (m_list) {
        for (unsigned i = 0; i < m_count; i++) {
            if (m_list[i])
                hbFree(m_list[i]);
        }
        hbFree(m_list);
        m_count = 0;
        m_list = 0;
    }
    m_mutex.unlock();
}

char **CtemicBthsCtrlApi::getBthsList(unsigned *count)
{
    CHBTrace trace(&traceGetBthsList);
    m_mutex.lock(-1);
    if (!m_list && !m_registered)
        trace.info(sGetBthsListListIsNotAvailableBecauseService);
    else if (!m_list && m_registered)
        trace.info(sGetBthsListListIsNotAvaiableButSerivce);
    if (count)
        *count = m_count;
    m_mutex.unlock();
    return m_list;
}

char **CtemicBthsCtrlApi::ctrlStrings()
{
    unsigned n = 0;
    if (!m_registrationMsgs) {
        m_registrationMsgs = (char **)hbMalloc(12);
        if (!m_registrationMsgs) {
            hbFatal(159, sCtemicBthsCtrlApiCpp,
                    sGetSSSRegistrationMsgNoMemoryForRegistrationMessages);
            return 0;
        }
        for (; bthsCtrlStrings[n]; n++) {
            m_registrationMsgs[n] = (char *)hbMalloc(hbStrlen(name()) + hbStrlen(bthsCtrlStrings[n]));
            if (m_registrationMsgs[n])
                hbSprintf(m_registrationMsgs[n], bthsCtrlStrings[n], name());
            else
                hbFatal(173, sCtemicBthsCtrlApiCpp,
                        sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormal);
        }
        m_registrationMsgs[n] = 0;
    }
    return m_registrationMsgs;
}

GCFStruct *CtemicBthsCtrlApi::createEvent(const char *service, const char *name)
{
    GCFStruct *gcf = 0;
    if (GCFStruct_CreateEvent(service, name, &gcf)) {
        if (gcf) {
            GCFStruct_FreeGCFStruct(gcf);
            gcf = 0;
        }
    }
    return gcf;
}

int CtemicBthsCtrlApi::sendGCF(GCFStruct **gcf)
{
    int ok = 1;
    CHBTrace trace(&traceSendGCF);
    if (!gcf || !*gcf) {
        trace.error(sSendGCFNoGcfString);
        return 0;
    }
    if (!Ctemicscpapi::send(*gcf, 0)) {
        trace.error(sSendGCFErrorExecutingExecuteSSSCall);
        ok = 0;
    }
    if (GCFStruct_FreeGCFStruct(*gcf)) {
        trace.error(sSendGCFNotAbleToFreeGcfStruct);
        ok = 0;
    }
    *gcf = 0;
    return ok;
}

void CtemicBthsCtrlApi::mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                           CtemicscpCallback *callback)
{
    char **list = 0;
    unsigned count = 0;
    CHBTrace trace(&traceMapGCFMessageToApi);
    trace.info(sMapGCFMessageToApi, name.c_str());
    if (!gcf)
        trace.info(sMapGCFMessageToApiGcfStructIsNull);
    else if (!gcf->dest || !gcf->dest->name)
        trace.info(sMapGCFMessageToApiNullPointerAddress);
    else if (!StarRec_PAL_strlen(gcf->dest->name))
        trace.info(sMapGCFMessageToApiEmptyAddress);
    else if (gcf->type == 2) {
        if (!StarRec_PAL_strcmp(gcf->dest->name, sRcCtrlGetRemoteCtrls)) {
            m_mutex.lock(-1);
            if (m_list)
                trace.info(sMapGCFMessageToApiBthsListIsAlreadyFilledIgnoredMessage);
            else {
                trace.info(sMapGCFMessageToApiFillTable);
                list = parseBthsList(gcf, &count);
                if (!m_list) {
                    m_list = list;
                    m_count = count;
                } else {
                    trace.info(sMapGCFMessageToApiThereHaveBeenDifferentCallsFor);
                    for (unsigned i = 0; i < count; i++) {
                        if (list[i])
                            hbFree(list[i]);
                    }
                    hbFree(list);
                }
            }
            m_mutex.unlock();
        } else if (!StarRec_PAL_strcmp(gcf->dest->name, sData)) {
            char *error = 0;
            if (!GCFStruct_GetIdentifier(gcf, sError, &error)) {
                if (StarRec_PAL_strcmp(sSendDataErrorNone, error))
                    trace.info(sMapGCFMessageToApiErrorSendingMessage, error);
            }
        }
    }
}

void CtemicBthsCtrlApi::requestInstances()
{
    CHBString command(sRcCtrlGetRemoteCtrls);
    GCFStruct *gcf = createGCFStruct(command.c_str());
    CHBTrace trace(&traceRequestInstances);
    if (gcf) {
        if (!Ctemicscpapi::send(gcf, 0))
            trace.info(sRequestInstancesNotAbleToSendMessage);
        if (GCFStruct_FreeGCFStruct(gcf))
            trace.info(sRequestInstancesNotAbleToFreeGCFStruct);
    } else
        trace.info(sRequestInstancesGetNoGcfStruct);
}

void CtemicBthsCtrlApi::sendHuVersion(const char *version)
{
    CHBTrace trace(&traceSendHuVersion);
    if (!version)
        trace.error(sSendHuVersionVersionInNull);
    else {
        GCFStruct *gcf = createEvent(sRcCtrl, sEventMainunitVersion);
        if (!gcf)
            trace.error(sSendHuVersionDontGotAGcfStruct);
        else if (GCFStruct_AppendStringFV(gcf, sVersion, version))
            trace.error(sSendHuVersionNotAbleToAddSequenceString);
        else
            sendGCF(&gcf);
        freeGCF(&gcf);
    }
}

char **CtemicBthsCtrlApi::parseBthsList(GCFStruct *gcf, unsigned *length)
{
    char **list = 0;
    unsigned i = 0;
    CHBTrace trace(&traceParseBthsList);
    trace.info(sParseBthsListParseList);
    GCFFV *names = 0;
    unsigned count = 0;
    char *result = 0;
    if ((!gcf || !length) != 0) {
        trace.info(sParseBthsListGcfMsgIsNullOrU32length);
        return 0;
    }
    int error = GCFStruct_GetIdentifier(gcf, sResult, &result);
    if (!error) {
        if (StarRec_PAL_strcmp(sRcCtrlOk, result)) {
            trace.info(sParseBthsListError, result);
            return 0;
        }
    } else {
        trace.info(sParseBthsListNotAbleToParseForI, sResult, error);
        return 0;
    }
    trace.info(sParseBthsListResultOk);
    error = GCFStruct_GetNextFV4Name(gcf->params, sRemotectrlName, &names);
    if (error) {
        trace.info(sParseBthsListNotAbleToParseForI, sRemotectrlName, error);
        return 0;
    }
    if (!names) {
        trace.info(sParseBthsListOneListIsNull);
        return 0;
    }
    error = GCFFV_GetListSize(names, &count);
    if (error) {
        trace.info(sParseBthsListNotAbleToParsePNameListFor, error);
        return 0;
    }
    if (names->valueType != 5) {
        trace.info(sParseBthsListWrongType);
        return 0;
    }
    *length = count;
    list = (char **)hbMalloc(count * sizeof(char *));
    if (!list) {
        trace.info(sParseBthsListReturnListIsNull);
        return 0;
    }
    hbMemset(list, 0, *length * sizeof(char *));
    trace.info(sParseBthsListPNameListD, count);
    GCFFV *item = (GCFFV *)names->value;
    while (item && i < count) {
        if (item->valueType != 2) {
            trace.info(sParseBthsListPNameListElementIsFromWrongType);
            goto failed;
        }
        trace.info(sText, item->value);
        list[i] = (char *)hbMalloc(StarRec_PAL_strlen(item->value) + 1);
        if (!list[i]) {
            trace.error(sParseBthsListNoMemoryFoCBthsName);
            goto failed;
        }
        hbStrcpy(list[i], item->value);
        i++;
        item = item->next;
    }
    trace.info(sText2);
    return list;
failed:
    for (unsigned k = 0; k < count; k++) {
        if (list[k])
            hbFree(list[k]);
    }
    hbFree(list);
    count = 0;
    return 0;
}

