/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN14CtemicphoneapiC1EPKcS1_S1_=0x09234a94 _ZN12CtemicscpapiC2EPKc=0x089eab48 _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 _ZTV14Ctemicphoneapi=0x099eca0c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphoneapi.h"

extern const CHBTraceInfo tracePhoneApi __asm__("d_09d835a8");
extern const char *const phoneCtrlMessages[] __asm__("d_09a5d1cc");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
unsigned hbStrlen(const char *s) __asm__("FUN_08048f00");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_0804cc08");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int StarRec_PAL_sprintf(char *dst, const char *format, ...) __asm__("FUN_0804bf58");
}
extern const char sParameterNull[] __asm__("s_099ed128");
extern const char sNoStrings[] __asm__("s_099ed164");
extern const char sMost[] __asm__("s_099ed1a8");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessages[] __asm__("s_099ecc4c");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormalRegMessage[] __asm__("s_099ecc9c");
extern const char sMapGCFMessageToApiMessageIsInPhoneApiS[] __asm__("s_099ecd00");
extern const char sUnlock[] __asm__("s_099ecd44");
extern const char sDial[] __asm__("s_099ecd4c");
extern const char sHangup[] __asm__("s_099ecd54");
extern const char sGetLockState[] __asm__("s_099ecd5c");
extern const char sAccept[] __asm__("s_099ecd6c");
extern const char sGetSignalQuality[] __asm__("s_099ecd74");
extern const char sGetRegisterState[] __asm__("s_099ecd88");
extern const char sGetCallList[] __asm__("s_099ecd9c");
extern const char sSendDTMF[] __asm__("s_099ecdac");
extern const char sSetEventDestination[] __asm__("s_099ecdb8");
extern const char sSetHandsfree[] __asm__("s_099ecdd0");
extern const char sGetHandsfree[] __asm__("s_099ecde0");
extern const char sGetPowerState[] __asm__("s_099ecdf0");
extern const char sGetCradleState[] __asm__("s_099ece00");
extern const char sGetNetworkOperator[] __asm__("s_099ece10");
extern const char sMpyReplace[] __asm__("s_099ece24");
extern const char sMpyReject[] __asm__("s_099ece34");
extern const char sMpyCallTransfer[] __asm__("s_099ece40");
extern const char sMpySelect[] __asm__("s_099ece54");
extern const char sMemoryDial[] __asm__("s_099ece60");
extern const char sHold[] __asm__("s_099ece6c");
extern const char sResume[] __asm__("s_099ece74");
extern const char sMpySwap[] __asm__("s_099ece7c");
extern const char sMpyConference[] __asm__("s_099ece88");
extern const char sSmsPeekDetail[] __asm__("s_099ece98");
extern const char sSmsReadProperty[] __asm__("s_099ecea8");
extern const char sSmsDelete[] __asm__("s_099ecebc");
extern const char sSmsReadDetail[] __asm__("s_099ecec8");
extern const char sSmsSendPDU[] __asm__("s_099eced8");
extern const char sReadSIMID[] __asm__("s_099ecee8");
extern const char sReadIMEI[] __asm__("s_099ecef4");
extern const char sReadIMSI[] __asm__("s_099ecf00");
extern const char sGetInbandRinging[] __asm__("s_099ecf0c");
extern const char sGetEchoCancellation[] __asm__("s_099ecf20");
extern const char sReadVoiceMailNumber[] __asm__("s_099ecf38");
extern const char sSsClir[] __asm__("s_099ecf50");
extern const char sSsCallWaiting[] __asm__("s_099ecf5c");
extern const char sGetBatteryCharge[] __asm__("s_099ecf6c");
extern const char sSwitchOFF[] __asm__("s_099ecf80");
extern const char sSwitchON[] __asm__("s_099ecf8c");
extern const char sPhoneEvLockstate[] __asm__("s_099ecf98");
extern const char sPhoneEvSimstate[] __asm__("s_099ecfac");
extern const char sPhoneEvCalllist[] __asm__("s_099ecfc0");
extern const char sPhoneEvSignalquality[] __asm__("s_099ecfd4");
extern const char sPhoneEvRegisterstate[] __asm__("s_099ecfec");
extern const char sPhoneEvHandsfree[] __asm__("s_099ed004");
extern const char sPhoneEvPowerstate[] __asm__("s_099ed018");
extern const char sPhoneEvCradlestate[] __asm__("s_099ed02c");
extern const char sPhoneEvNetworkoperator[] __asm__("s_099ed044");
extern const char sPhoneEvInbandRinging[] __asm__("s_099ed060");
extern const char sPhoneEvEchoCancellation[] __asm__("s_099ed078");
extern const char sPhoneEvSmsReceived[] __asm__("s_099ed094");
extern const char sPhoneEvClir[] __asm__("s_099ed0ac");
extern const char sPhoneEvCallwaiting[] __asm__("s_099ed0bc");
extern const char sPhoneEvBatterycharge[] __asm__("s_099ed0d4");
extern const char sMapGCFMessageToApiNotKnowAddressS[] __asm__("s_099ed0ec");

char **Ctemicphoneapi::ctrlStrings()
{
    CHBTrace trace(&tracePhoneApi);
    int i = 0;
    if (!m_connection)
        return 0;
    if (!m_ctrlStrings) {
        m_ctrlStrings = (char **)hbMalloc(12);
        if (!m_ctrlStrings) {
            trace.error(sGetSSSRegistrationMsgNoMemoryForRegistrationMessages);
            return 0;
        }
        for (i = 0; phoneCtrlMessages[i]; i++) {
            m_ctrlStrings[i] = (char *)hbMalloc(StarRec_PAL_strlen(name()) + StarRec_PAL_strlen(phoneCtrlMessages[i]));
            if (m_ctrlStrings[i])
                StarRec_PAL_sprintf(m_ctrlStrings[i], phoneCtrlMessages[i], name());
            else
                trace.error(sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormalRegMessage);
        }
        m_ctrlStrings[i] = 0;
    }
    return m_ctrlStrings;
}

void Ctemicphoneapi::mapGCFMessageToApi(CtemicscpapiListener *api, const CHBString &name, GCFStruct *gcf,
                                        CtemicscpCallback *cookie)
{
    CtemicphoneapiListener *listener = 0;
    CHBTrace trace(&tracePhoneApi);
    trace.info(sMapGCFMessageToApiMessageIsInPhoneApiS, name.c_str());
    if (api)
        listener = (CtemicphoneapiListener *)api->listener();
    if (((listener == 0) | (gcf == 0)) == 0) {
        if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sUnlock).c_str()) == 0)
            respUnlock(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sDial).c_str()) == 0)
            respDial(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sHangup).c_str()) == 0)
            respHangup(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetLockState).c_str()) == 0)
            respLockState(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sAccept).c_str()) == 0)
            respHangupAll(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetSignalQuality).c_str()) == 0)
            respSignalQuality(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetRegisterState).c_str()) == 0)
            respRegisterState(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetCallList).c_str()) == 0)
            respCallList(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSendDTMF).c_str()) == 0)
            respSendDTMF(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSetEventDestination).c_str()) == 0)
            respSetEventDestination(gcf);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSetHandsfree).c_str()) == 0)
            respHandsfree(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetHandsfree).c_str()) == 0)
            respHandsfree(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetPowerState).c_str()) == 0)
            respPowerState(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetCradleState).c_str()) == 0)
            respCradleState(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetNetworkOperator).c_str()) == 0)
            respNetworkOperator(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMpyReplace).c_str()) == 0)
            respMPYReplace(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMpyReject).c_str()) == 0)
            respMPYReject(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMpyCallTransfer).c_str()) == 0)
            respMPYCallTransfer(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMpySelect).c_str()) == 0)
            respMPYSelect(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMemoryDial).c_str()) == 0)
            respMemoryDial(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sHold).c_str()) == 0)
            respHold(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sResume).c_str()) == 0)
            respResume(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMpySwap).c_str()) == 0)
            respMPYSwap(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sMpyConference).c_str()) == 0)
            respMPYConference(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSmsPeekDetail).c_str()) == 0)
            respSMSPeekDetail(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSmsReadProperty).c_str()) == 0)
            respSMSReadProperty(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSmsDelete).c_str()) == 0)
            respSMSDelete(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSmsReadDetail).c_str()) == 0)
            respSMSReadDetail(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSmsSendPDU).c_str()) == 0)
            respSMSSendPDU(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sReadSIMID).c_str()) == 0)
            respReadSIMID(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sReadIMEI).c_str()) == 0)
            respReadIMEI(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sReadIMSI).c_str()) == 0)
            respReadIMSI(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetInbandRinging).c_str()) == 0)
            respInbandRinging(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetEchoCancellation).c_str()) == 0)
            respEchoCancellation(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sReadVoiceMailNumber).c_str()) == 0)
            respVoiceMailNumber(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSsClir).c_str()) == 0)
            respCLIR(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSsCallWaiting).c_str()) == 0)
            respCallWaiting(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetBatteryCharge).c_str()) == 0)
            respBatteryCharge(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSwitchOFF).c_str()) == 0)
            respSwitchOff(listener, gcf, cookie);
        else if (gcf->type == 2 && gcf->dest->name &&
            StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSwitchON).c_str()) == 0)
            respSwitchOn(listener, gcf, cookie);
        else if (gcf->type == 4) {
            if (StarRec_PAL_strcmp(sPhoneEvLockstate, gcf->name) == 0)
                eventLockState(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvSimstate, gcf->name) == 0)
                eventSimState(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvCalllist, gcf->name) == 0)
                eventCallList(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvSignalquality, gcf->name) == 0)
                eventSignalQuality(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvRegisterstate, gcf->name) == 0)
                eventRegisterState(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvHandsfree, gcf->name) == 0)
                eventHandsfree(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvPowerstate, gcf->name) == 0)
                eventPowerState(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvCradlestate, gcf->name) == 0)
                eventCradleState(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvNetworkoperator, gcf->name) == 0)
                eventNetworkOperator(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvInbandRinging, gcf->name) == 0)
                eventInbandRinging(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvEchoCancellation, gcf->name) == 0)
                eventEchoCancellation(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvSmsReceived, gcf->name) == 0)
                eventSMSReceived(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvClir, gcf->name) == 0)
                eventCLIR(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvCallwaiting, gcf->name) == 0)
                eventCallWaiting(listener, gcf);
            else if (StarRec_PAL_strcmp(sPhoneEvBatterycharge, gcf->name) == 0)
                respBatteryCharge(listener, gcf, 0);
        } else if (gcf->type == 5) {
        } else if (gcf->type == 1 || gcf->type == 2) {
            if (gcf->dest->name && hbStrlen(gcf->dest->name))
                trace.warning(sMapGCFMessageToApiNotKnowAddressS, gcf->dest->name);
        }
    }
}

Ctemicphoneapi::Ctemicphoneapi(const char *threadName, const char *connection, const char *service)
    : Ctemicscpapi(threadName), m_connection(0), m_service(0), m_mostConnection(0), m_ctrlStrings(0), m_156(0), m_muted(1), m_redialId(0)
{
    CHBTrace trace(&tracePhoneApi);
    if (((connection == 0) | (service == 0)) != 0) {
        trace.error(sParameterNull);
    } else {
        m_connection = new CHBString(connection);
        m_service = new CHBString(service);
        m_mostConnection = new CHBString(connection);
        if (!m_connection || !m_service || !m_mostConnection)
            trace.error(sNoStrings);
        else
            *m_mostConnection += sMost;
    }
}
