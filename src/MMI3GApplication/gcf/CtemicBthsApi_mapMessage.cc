/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN13CBthsApiReplyC1EP9GCFStruct=0x08fd14c4 */

#include "CtemicBthsApiState.h"
#include "CHBTrace.h"

extern "C" {
int compareString(const char *a, const char *b) __asm__("FUN_0804b60c");
void *fillMemory(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
char *copyString(char *d, const char *s, unsigned size) __asm__("FUN_0804c8a4");
unsigned stringLength(const char *s) __asm__("FUN_08048f00");
int compareText(const char *a, const char *b, unsigned size) __asm__("FUN_08049440");
}

extern const CHBTraceInfo traceMapMessage __asm__("d_09d78dc8");
extern const char msgMapMessage[] __asm__("s_09961ccc");
extern const char msgNoCallbackObject[] __asm__("s_09961cf8");
extern const char msgNoStructure[] __asm__("s_09961d30");
extern const char msgNoCallback[] __asm__("s_09961d6c");
extern const char msgUnknownSource[] __asm__("s_09961db8");
extern const char msgUnknownDestination[] __asm__("s_09961e00");
extern const char msgSelectFunction[] __asm__("s_09961e4c");
extern const char namePing[] __asm__("s_09961e80");
extern const char nameUnlock[] __asm__("s_09961e88");
extern const char nameDial[] __asm__("s_09961e90");
extern const char nameHangup[] __asm__("s_09961e98");
extern const char nameGetLockState[] __asm__("s_09961ea0");
extern const char nameGetPinCount[] __asm__("s_09961eb0");
extern const char nameAccept[] __asm__("s_09961ec0");
extern const char nameGetSignalQuality[] __asm__("s_09961ec8");
extern const char nameGetRegisterState[] __asm__("s_09961edc");
extern const char nameGetCallList[] __asm__("s_09961ef0");
extern const char nameSendDTMF[] __asm__("s_09961f00");
extern const char nameSetHandsfree[] __asm__("s_09961f0c");
extern const char nameGetHandsfree[] __asm__("s_09961f1c");
extern const char nameGetPowerState[] __asm__("s_09961f2c");
extern const char nameSetCradleState[] __asm__("s_09961f3c");
extern const char nameGetNetworkOperator[] __asm__("s_09961f4c");
extern const char nameMPYRelease[] __asm__("s_09961f60");
extern const char nameMemoryDial[] __asm__("s_09961f70");
extern const char nameHold[] __asm__("s_09961f7c");
extern const char nameResume[] __asm__("s_09961f84");
extern const char nameMPYSwap[] __asm__("s_09961f8c");
extern const char nameMPYReplace[] __asm__("s_09961f98");
extern const char nameMPYConference[] __asm__("s_09961fa8");
extern const char nameSMSGetDetail[] __asm__("s_09961fb8");
extern const char nameGetDetailByState[] __asm__("s_09961fc8");
extern const char nameSMSGetBufferState[] __asm__("s_09961fdc");
extern const char nameSMSReadStorages[] __asm__("s_09961ff0");
extern const char nameSMSDelete[] __asm__("s_09962004");
extern const char nameSMSReadDetail[] __asm__("s_09962010");
extern const char nameSMSSend[] __asm__("s_09962020");
extern const char nameChangeState[] __asm__("s_0996202c");
extern const char nameSMSSendStored[] __asm__("s_0996203c");
extern const char nameSMSWrite[] __asm__("s_0996204c");
extern const char nameReadIMSI[] __asm__("s_09962058");
extern const char nameReadSIMID[] __asm__("s_09962064");
extern const char nameReadIMEI[] __asm__("s_09962070");
extern const char nameSwitchOn[] __asm__("s_0996207c");
extern const char nameSwitchOff[] __asm__("s_09962088");
extern const char nameVolumeReport[] __asm__("s_09962094");
extern const char nameSetMicMute[] __asm__("s_099620a4");
extern const char nameSelectNetworkOperator[] __asm__("s_099620b0");
extern const char nameSetSIMState[] __asm__("s_099620c8");
extern const char nameReadOperatorList[] __asm__("s_099620d8");
extern const char nameGetStates[] __asm__("s_099620ec");
extern const char nameGetSMSC[] __asm__("s_099620f8");
extern const char nameSetSMSC[] __asm__("s_09962104");
extern const char nameSmsSettings[] __asm__("s_09962110");
extern const char nameGetCLIR[] __asm__("s_09962120");
extern const char nameSetCLIR[] __asm__("s_0996212c");
extern const char nameChangeUnlockCode[] __asm__("s_09962138");
extern const char nameGetMissedCalls[] __asm__("s_0996214c");
extern const char nameCallBarring[] __asm__("s_0996215c");
extern const char nameCallForward[] __asm__("s_0996216c");
extern const char nameCallWaiting[] __asm__("s_0996217c");
extern const char nameGetPhonebooks[] __asm__("s_0996218c");
extern const char namePhonebookLock[] __asm__("s_0996219c");
extern const char namePhonebookIdent[] __asm__("s_099621ac");
extern const char nameReadPhonebookProperty[] __asm__("s_099621bc");
extern const char nameReadPhonebookEntry[] __asm__("s_099621d4");
extern const char nameEditPhonebookEntry[] __asm__("s_099621e8");
extern const char nameCreatePhonebookEntry[] __asm__("s_099621fc");
extern const char nameDeletePhonebookEntry[] __asm__("s_09962214");
extern const char nameDeletePhonebook[] __asm__("s_0996222c");
extern const char nameMovePhonebookEntry[] __asm__("s_09962240");
extern const char nameProfileGetInfo[] __asm__("s_09962254");
extern const char nameProfileSelect[] __asm__("s_09962264");
extern const char nameABTrustProfile[] __asm__("s_09962274");
extern const char nameABConfigWindow[] __asm__("s_09962288");
extern const char nameABViewWindow[] __asm__("s_0996229c");
extern const char nameGetDetails[] __asm__("s_099622ac");
extern const char nameABSearchSpeller[] __asm__("s_099622b8");
extern const char nameABDelete[] __asm__("s_099622cc");
extern const char nameABResolveNumber[] __asm__("s_099622d8");
extern const char nameABCreate[] __asm__("s_099622ec");
extern const char nameABEdit[] __asm__("s_099622f8");
extern const char nameSWDLReadFile[] __asm__("s_09962304");
extern const char nameSWDLGetFile[] __asm__("s_09962314");
extern const char nameEmergency[] __asm__("s_09962324");
extern const char nameGetSourceSelection[] __asm__("s_09962330");
extern const char nameGetLocateHanset[] __asm__("s_09962344");
extern const char msgUnhandledCall[] __asm__("s_09962358");
extern const char nameEventAvailable[] __asm__("s_0996239c");
extern const char nameEventAbort[] __asm__("s_099623b0");
extern const char nameEventVersion[] __asm__("s_099623c0");
extern const char nameEventSwdlprogress[] __asm__("s_099623d0");
extern const char nameEventSwdlFinished[] __asm__("s_099623e8");
extern const char msgUnhandledEvent[] __asm__("s_09962400");
extern const char msgControlIgnored[] __asm__("s_09962440");
extern const char msgUnknownResponse[] __asm__("s_099624a0");
extern const char msgResponseIgnored[] __asm__("s_099624e0");
extern const char nameAudioRequired[] __asm__("s_09962540");
extern const char nameSWDLGetVersion[] __asm__("s_09962550");
extern const char nameGetAvailable[] __asm__("s_09962564");
extern const char msgUnhandledResponse[] __asm__("s_09962574");

void CtemicBthsApi::mapGCFMessageToApi(CBthsApiCallbackProvider *provider, const CHBString &name, GCFStruct *gcf,
                                       int context)
{
    char function[50];
    CBthsApiCallback *callback = 0;
    CHBTrace trace(&traceMapMessage);
    trace.info(msgMapMessage, name.c_str());
    if (provider == 0)
        trace.error(msgNoCallbackObject);
    else
        callback = provider->callback();
    if (gcf == 0) {
        trace.error(msgNoStructure);
    } else if (callback == 0) {
        trace.error(msgNoCallback);
    } else if (gcf->type == 1) {
        if (gcf->dest == 0 || gcf->dest->name == 0 || stringLength(gcf->dest->name) == 0) {
            trace.error(msgUnknownSource);
        } else if (gcf->src == 0 || gcf->src->name == 0 || stringLength(gcf->src->name) == 0) {
            trace.error(msgUnknownDestination);
        } else {
        trace.info(msgSelectFunction);
        fillMemory(function, 0, 50);
        copyString(function, gcf->src->name + m_serviceName.length(), 49);
        if (compareString(function, namePing) == 0) {
            onPing(callback, gcf);
        } else if (compareString(function, nameUnlock) == 0) {
            onUnlock(callback, gcf);
        } else if (compareString(function, nameDial) == 0) {
            onDial(callback, gcf);
        } else if (compareString(function, nameHangup) == 0) {
            onHangup(callback, gcf);
        } else if (compareString(function, nameGetLockState) == 0) {
            onGetLockState(callback, gcf);
        } else if (compareString(function, nameGetPinCount) == 0) {
            onGetPinCount(callback, gcf);
        } else if (compareString(function, nameAccept) == 0) {
            onAccept(callback, gcf);
        } else if (compareString(function, nameGetSignalQuality) == 0) {
            onGetSignalQuality(callback, gcf);
        } else if (compareString(function, nameGetRegisterState) == 0) {
            onGetRegisterState(callback, gcf);
        } else if (compareString(function, nameGetCallList) == 0) {
            onGetCallList(callback, gcf);
        } else if (compareString(function, nameSendDTMF) == 0) {
            onSendDTMF(callback, gcf);
        } else if (compareString(function, nameSetHandsfree) == 0) {
            onSetHandsfree(callback, gcf);
        } else if (compareString(function, nameGetHandsfree) == 0) {
            onGetHandsfree(callback, gcf);
        } else if (compareString(function, nameGetPowerState) == 0) {
            onGetPowerState(callback, gcf);
        } else if (compareString(function, nameSetCradleState) == 0) {
            onSetCradleState(callback, gcf);
        } else if (compareString(function, nameGetNetworkOperator) == 0) {
            onGetNetworkOperator(callback, gcf);
        } else if (compareString(function, nameMPYRelease) == 0) {
            onMPYRelease(callback, gcf);
        } else if (compareString(function, nameMemoryDial) == 0) {
            onMemoryDial(callback, gcf);
        } else if (compareString(function, nameHold) == 0) {
            onHold(callback, gcf);
        } else if (compareString(function, nameResume) == 0) {
            onResume(callback, gcf);
        } else if (compareString(function, nameMPYSwap) == 0) {
            onMPYSwap(callback, gcf);
        } else if (compareString(function, nameMPYReplace) == 0) {
            onMPYReplace(callback, gcf);
        } else if (compareString(function, nameMPYConference) == 0) {
            onMPYConference(callback, gcf);
        } else if (compareString(function, nameSMSGetDetail) == 0) {
            onGetDetailByState(callback, gcf);
        } else if (compareString(function, nameGetDetailByState) == 0) {
            onGetDetailByState(callback, gcf);
        } else if (compareString(function, nameSMSGetBufferState) == 0) {
            onSMSGetBufferState(callback, gcf);
        } else if (compareString(function, nameSMSReadStorages) == 0) {
            onSMSReadStorages(callback, gcf);
        } else if (compareString(function, nameSMSDelete) == 0) {
            onSMSDelete(callback, gcf);
        } else if (compareString(function, nameSMSReadDetail) == 0) {
            onSMSReadDetail(callback, gcf);
        } else if (compareString(function, nameSMSSend) == 0) {
            onSMSSend(callback, gcf);
        } else if (compareString(function, nameChangeState) == 0) {
            onChangeState(callback, gcf);
        } else if (compareString(function, nameSMSSendStored) == 0) {
            onSMSSendStored(callback, gcf);
        } else if (compareString(function, nameSMSWrite) == 0) {
            onSMSWrite(callback, gcf);
        } else if (compareString(function, nameReadIMSI) == 0) {
            onReadIMSI(callback, gcf);
        } else if (compareString(function, nameReadSIMID) == 0) {
            onReadSIMID(callback, gcf);
        } else if (compareString(function, nameReadIMEI) == 0) {
            onReadIMEI(callback, gcf);
        } else if (compareString(function, nameSwitchOn) == 0) {
            onSwitchOn(callback, gcf);
        } else if (compareString(function, nameSwitchOff) == 0) {
            onSwitchOff(callback, gcf);
        } else if (compareString(function, nameVolumeReport) == 0) {
            onVolumeReport(callback, gcf);
        } else if (compareString(function, nameSetMicMute) == 0) {
            onSetMicMute(callback, gcf);
        } else if (compareString(function, nameSelectNetworkOperator) == 0) {
            onSelectNetworkOperator(callback, gcf);
        } else if (compareString(function, nameSetSIMState) == 0) {
            onSetSIMState(callback, gcf);
        } else if (compareString(function, nameReadOperatorList) == 0) {
            onReadOperatorList(callback, gcf);
        } else if (compareString(function, nameGetStates) == 0) {
            onGetStates(callback, gcf);
        } else if (compareString(function, nameGetSMSC) == 0) {
            onGetSMSC(callback, gcf);
        } else if (compareString(function, nameSetSMSC) == 0) {
            onSetSMSC(callback, gcf);
        } else if (compareString(function, nameSmsSettings) == 0) {
            onSmsSettings(callback, gcf);
        } else if (compareString(function, nameGetCLIR) == 0) {
            onGetCLIR(callback, gcf);
        } else if (compareString(function, nameSetCLIR) == 0) {
            onSetCLIR(callback, gcf);
        } else if (compareString(function, nameChangeUnlockCode) == 0) {
            onChangeUnlockCode(callback, gcf);
        } else if (compareString(function, nameGetMissedCalls) == 0) {
            onGetMissedCalls(callback, gcf);
        } else if (compareString(function, nameCallBarring) == 0) {
            onCallBarring(callback, gcf);
        } else if (compareString(function, nameCallForward) == 0) {
            onCallForward(callback, gcf);
        } else if (compareString(function, nameCallWaiting) == 0) {
            onCallWaiting(callback, gcf);
        } else if (compareString(function, nameGetPhonebooks) == 0) {
            onGetPhonebooks(callback, gcf);
        } else if (compareString(function, namePhonebookLock) == 0) {
            onPhonebookLock(callback, gcf);
        } else if (compareString(function, namePhonebookIdent) == 0) {
            onPhonebookIdent(callback, gcf);
        } else if (compareString(function, nameReadPhonebookProperty) == 0) {
            onReadPhonebookProperty(callback, gcf);
        } else if (compareString(function, nameReadPhonebookEntry) == 0) {
            onReadPhonebookEntry(callback, gcf);
        } else if (compareString(function, nameEditPhonebookEntry) == 0) {
            onEditPhonebookEntry(callback, gcf);
        } else if (compareString(function, nameCreatePhonebookEntry) == 0) {
            onCreatePhonebookEntry(callback, gcf);
        } else if (compareString(function, nameDeletePhonebookEntry) == 0) {
            onDeletePhonebookEntry(callback, gcf);
        } else if (compareString(function, nameDeletePhonebook) == 0) {
            onDeletePhonebook(callback, gcf);
        } else if (compareString(function, nameMovePhonebookEntry) == 0) {
            onMovePhonebookEntry(callback, gcf);
        } else if (compareString(function, nameProfileGetInfo) == 0) {
            onProfileGetInfo(callback, gcf);
        } else if (compareString(function, nameProfileSelect) == 0) {
            onProfileSelect(callback, gcf);
        } else if (compareString(function, nameABTrustProfile) == 0) {
            onABTrustProfile(callback, gcf);
        } else if (compareString(function, nameABConfigWindow) == 0) {
            onABConfigWindow(callback, gcf);
        } else if (compareString(function, nameABViewWindow) == 0) {
            onABViewWindow(callback, gcf);
        } else if (compareString(function, nameGetDetails) == 0) {
            onGetDetails(callback, gcf);
        } else if (compareString(function, nameABSearchSpeller) == 0) {
            onABSearchSpeller(callback, gcf);
        } else if (compareString(function, nameABDelete) == 0) {
            onABDelete(callback, gcf);
        } else if (compareString(function, nameABResolveNumber) == 0) {
            onABResolveNumber(callback, gcf);
        } else if (compareString(function, nameABCreate) == 0) {
            onABCreate(callback, gcf);
        } else if (compareString(function, nameABEdit) == 0) {
            onABEdit(callback, gcf);
        } else if (compareString(function, nameSWDLReadFile) == 0) {
            onSWDLReadFile(callback, gcf);
        } else if (compareString(function, nameSWDLGetFile) == 0) {
            onSWDLGetFile(callback, gcf);
        } else if (compareString(function, nameEmergency) == 0) {
            onEmergency(callback, gcf);
        } else if (compareString(function, nameGetSourceSelection) == 0) {
            onGetSourceSelection(callback, gcf);
        } else if (compareString(function, nameGetLocateHanset) == 0) {
            onGetLocateHanset(callback, gcf);
        } else {
            GCFStruct *request = gcf;
            trace.error(msgUnhandledCall, gcf->dest->name, gcf->src->name);
            sendResultResp(2, &request);
        }
        }
    } else if (gcf->type == 4) {
        if (compareString(gcf->name, nameEventAvailable) == 0) {
            onEventAvailable(callback, gcf);
        } else if (compareString(gcf->name, nameEventAbort) == 0) {
            onEventAbort(callback, gcf);
        } else if (compareString(gcf->name, nameEventVersion) == 0) {
            onEventVersion(callback, gcf);
        } else if (compareString(gcf->name, nameEventSwdlprogress) == 0) {
            onEventSwdlprogress(callback, gcf);
        } else if (compareString(gcf->name, nameEventSwdlFinished) == 0) {
            onEventSwdlFinished(callback, gcf);
        } else {
            trace.info(msgUnhandledEvent, gcf->name);
        }
    } else if (gcf->type == 5) {
        trace.info(msgControlIgnored);
    } else if (gcf->type == 2) {
        if (gcf->dest == 0 || gcf->dest->name == 0 || stringLength(gcf->dest->name) == 0) {
            trace.info(msgUnknownResponse);
        } else {
        if (compareText(gcf->dest->name, m_connectionType.c_str(), m_connectionType.length()) != 0) {
            trace.info(msgResponseIgnored, gcf->dest->name);
            return;
        }
        fillMemory(function, 0, 50);
        copyString(function, gcf->dest->name + m_connectionType.length(), 49);
        if (compareString(function, nameAudioRequired) == 0) {
            onAudioRequired(callback, gcf, context);
        } else if (compareString(function, nameSWDLGetVersion) == 0) {
            onSWDLGetVersion(callback, gcf, context);
        } else if (compareString(function, nameGetAvailable) == 0) {
            onGetAvailable(callback, gcf, context);
        } else {
            trace.info(msgUnhandledResponse, gcf->dest->name);
        }
        }
    }
}
