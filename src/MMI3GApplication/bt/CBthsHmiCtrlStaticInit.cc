/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

#include "CHBString.h"

class CHBEvent;

void constructEvent(CHBEvent *event, int manualReset, int signalled) __asm__("FUN_08084800");
void destroyEvent(CHBEvent *event) __asm__("FUN_08084844");
void constructString(CHBString *text, const char *value) __asm__("FUN_08078040");
void destroyString(CHBString *text) __asm__("FUN_08077774");

extern CHBEvent supplementaryServiceEvent __asm__("d_09cfca38");
extern CHBString supplementaryServiceNames[4] __asm__("d_09cfca28");
extern const char nameSsClir[] __asm__("s_0965ebc0");
extern const char nameSsCallWaiting[] __asm__("s_0965ebc8");
extern const char nameSsCallForward[] __asm__("s_0965ebd8");
extern const char nameSsFacilityLock[] __asm__("s_0965ebe8");

extern const CHBTraceInfo traceCtor __asm__("d_09cfcf2c");
extern const char nameCtor[] __asm__("s_0965d2b4");
extern const CHBTraceInfo traceDtor __asm__("d_09cfcf20");
extern const char nameDtor[] __asm__("s_0965d2e4");
extern const CHBTraceInfo traceRequestBthsHmiCtrlStartup __asm__("d_09cfcf14");
extern const char nameRequestBthsHmiCtrlStartup[] __asm__("s_0965d314");
extern const CHBTraceInfo traceRequestSwitchAudio __asm__("d_09cfcf08");
extern const char nameRequestSwitchAudio[] __asm__("s_0965d358");
extern const CHBTraceInfo traceOnEventVersion __asm__("d_09cfcefc");
extern const char nameOnEventVersion[] __asm__("s_0965d398");
extern const CHBTraceInfo traceUpdateHandsFreeMode __asm__("d_09cfcef0");
extern const char nameUpdateHandsFreeMode[] __asm__("s_0965d3d4");
extern const CHBTraceInfo traceOnDialNumber __asm__("d_09cfcee4");
extern const char nameOnDialNumber[] __asm__("s_0965d414");
extern const CHBTraceInfo traceOnHangupCall __asm__("d_09cfced8");
extern const char nameOnHangupCall[] __asm__("s_0965d44c");
extern const CHBTraceInfo traceOnAcceptCall __asm__("d_09cfcecc");
extern const char nameOnAcceptCall[] __asm__("s_0965d484");
extern const CHBTraceInfo traceOnPhoneEnable __asm__("d_09cfcec0");
extern const char nameOnPhoneEnable[] __asm__("s_0965d4bc");
extern const CHBTraceInfo traceOnChangeUnlockCode __asm__("d_09cfceb4");
extern const char nameOnChangeUnlockCode[] __asm__("s_0965d4f4");
extern const CHBTraceInfo traceOnSendDTMF __asm__("d_09cfcea8");
extern const char nameOnSendDTMF[] __asm__("s_0965d534");
extern const CHBTraceInfo traceOnHandsFreeOnOff __asm__("d_09cfce9c");
extern const char nameOnHandsFreeOnOff[] __asm__("s_0965d56c");
extern const CHBTraceInfo traceOnGetPowerState __asm__("d_09cfce90");
extern const char nameOnGetPowerState[] __asm__("s_0965d5a8");
extern const CHBTraceInfo traceOnMPYRelease __asm__("d_09cfce84");
extern const char nameOnMPYRelease[] __asm__("s_0965d5e4");
extern const CHBTraceInfo traceOnResume __asm__("d_09cfce78");
extern const char nameOnResume[] __asm__("s_0965d61c");
extern const CHBTraceInfo traceOnHold __asm__("d_09cfce6c");
extern const char nameOnHold[] __asm__("s_0965d650");
extern const CHBTraceInfo traceOnMPYSwap __asm__("d_09cfce60");
extern const char nameOnMPYSwap[] __asm__("s_0965d684");
extern const CHBTraceInfo traceOnMPYConference __asm__("d_09cfce54");
extern const char nameOnMPYConference[] __asm__("s_0965d6b8");
extern const CHBTraceInfo traceOnSetCradleState __asm__("d_09cfce48");
extern const char nameOnSetCradleState[] __asm__("s_0965d6f4");
extern const CHBTraceInfo traceOnLockState __asm__("d_09cfce3c");
extern const char nameOnLockState[] __asm__("s_0965d730");
extern const CHBTraceInfo traceOnSignalQuality __asm__("d_09cfce30");
extern const char nameOnSignalQuality[] __asm__("s_0965d768");
extern const CHBTraceInfo traceOnRegisterState __asm__("d_09cfce24");
extern const char nameOnRegisterState[] __asm__("s_0965d7a4");
extern const CHBTraceInfo traceOnGetNetworkOperator __asm__("d_09cfce18");
extern const char nameOnGetNetworkOperator[] __asm__("s_0965d7e0");
extern const CHBTraceInfo traceOnGetCallList __asm__("d_09cfce0c");
extern const char nameOnGetCallList[] __asm__("s_0965d820");
extern const CHBTraceInfo traceOnGetHandsFree __asm__("d_09cfce00");
extern const char nameOnGetHandsFree[] __asm__("s_0965d858");
extern const CHBTraceInfo traceOnGetActivationState __asm__("d_09cfcdf4");
extern const char nameOnGetActivationState[] __asm__("s_0965d894");
extern const CHBTraceInfo traceOnGetNADState __asm__("d_09cfcde8");
extern const char nameOnGetNADState[] __asm__("s_0965d8d4");
extern const CHBTraceInfo traceOnGetNetworkIdentifiers __asm__("d_09cfcddc");
extern const char nameOnGetNetworkIdentifiers[] __asm__("s_0965d90c");
extern const CHBTraceInfo traceOnGetDisconnectReason __asm__("d_09cfcdd0");
extern const char nameOnGetDisconnectReason[] __asm__("s_0965d950");
extern const CHBTraceInfo traceOnGetMICMuteState __asm__("d_09cfcdc4");
extern const char nameOnGetMICMuteState[] __asm__("s_0965d990");
extern const CHBTraceInfo traceOnGetCallDurationList __asm__("d_09cfcdb8");
extern const char nameOnGetCallDurationList[] __asm__("s_0965d9cc");
extern const CHBTraceInfo traceOnActivationStateUpdate __asm__("d_09cfcdac");
extern const char nameOnActivationStateUpdate[] __asm__("s_0965da0c");
extern const CHBTraceInfo traceOnNADStateUpdate __asm__("d_09cfcda0");
extern const char nameOnNADStateUpdate[] __asm__("s_0965da50");
extern const CHBTraceInfo traceOnLockStateUpdate __asm__("d_09cfcd94");
extern const char nameOnLockStateUpdate[] __asm__("s_0965da8c");
extern const CHBTraceInfo traceOnSignalQualityUpdate __asm__("d_09cfcd88");
extern const char nameOnSignalQualityUpdate[] __asm__("s_0965dac8");
extern const CHBTraceInfo traceOnRegisterStateUpdate __asm__("d_09cfcd7c");
extern const char nameOnRegisterStateUpdate[] __asm__("s_0965db08");
extern const CHBTraceInfo traceOnNetworkProviderUpdate __asm__("d_09cfcd70");
extern const char nameOnNetworkProviderUpdate[] __asm__("s_0965db48");
extern const CHBTraceInfo traceOnNetworkTypeUpdate __asm__("d_09cfcd64");
extern const char nameOnNetworkTypeUpdate[] __asm__("s_0965db8c");
extern const CHBTraceInfo traceOnNetworkIdentifiersUpdate __asm__("d_09cfcd58");
extern const char nameOnNetworkIdentifiersUpdate[] __asm__("s_0965dbcc");
extern const CHBTraceInfo traceOnCallListUpdate __asm__("d_09cfcd4c");
extern const char nameOnCallListUpdate[] __asm__("s_0965dc14");
extern const CHBTraceInfo traceOnDisconnectReasonUpdate __asm__("d_09cfcd40");
extern const char nameOnDisconnectReasonUpdate[] __asm__("s_0965dc50");
extern const CHBTraceInfo traceOnHandsFreeModeUpdate __asm__("d_09cfcd34");
extern const char nameOnHandsFreeModeUpdate[] __asm__("s_0965dc94");
extern const CHBTraceInfo traceOnMICMuteStateUpdate __asm__("d_09cfcd28");
extern const char nameOnMICMuteStateUpdate[] __asm__("s_0965dcd4");
extern const CHBTraceInfo traceOnCallDurationListUpdate __asm__("d_09cfcd1c");
extern const char nameOnCallDurationListUpdate[] __asm__("s_0965dd14");
extern const CHBTraceInfo traceResponseNetworkRegistration __asm__("d_09cfcd10");
extern const char nameResponseNetworkRegistration[] __asm__("s_0965dd58");
extern const CHBTraceInfo traceResponseNetworkSearch __asm__("d_09cfcd04");
extern const char nameResponseNetworkSearch[] __asm__("s_0965dda0");
extern const CHBTraceInfo traceResponseAbortNetworkSearch __asm__("d_09cfccf8");
extern const char nameResponseAbortNetworkSearch[] __asm__("s_0965dde0");
extern const CHBTraceInfo traceResponseDialNumber __asm__("d_09cfccec");
extern const char nameResponseDialNumber[] __asm__("s_0965de28");
extern const CHBTraceInfo traceResponseAcceptCall __asm__("d_09cfcce0");
extern const char nameResponseAcceptCall[] __asm__("s_0965de68");
extern const CHBTraceInfo traceResponseHangupCall __asm__("d_09cfccd4");
extern const char nameResponseHangupCall[] __asm__("s_0965dea8");
extern const CHBTraceInfo traceResponseSwapCalls __asm__("d_09cfccc8");
extern const char nameResponseSwapCalls[] __asm__("s_0965dee8");
extern const CHBTraceInfo traceResponseJoinCalls __asm__("d_09cfccbc");
extern const char nameResponseJoinCalls[] __asm__("s_0965df24");
extern const CHBTraceInfo traceResponseSplitCall __asm__("d_09cfccb0");
extern const char nameResponseSplitCall[] __asm__("s_0965df60");
extern const CHBTraceInfo traceResponsePhoneEnable __asm__("d_09cfcca4");
extern const char nameResponsePhoneEnable[] __asm__("s_0965df9c");
extern const CHBTraceInfo traceResponseRestoreFactorySettings __asm__("d_09cfcc98");
extern const char nameResponseRestoreFactorySettings[] __asm__("s_0965dfdc");
extern const CHBTraceInfo traceResponseTelPower __asm__("d_09cfcc8c");
extern const char nameResponseTelPower[] __asm__("s_0965e028");
extern const CHBTraceInfo traceResponseInvalidTelephony __asm__("d_09cfcc80");
extern const char nameResponseInvalidTelephony[] __asm__("s_0965e064");
extern const CHBTraceInfo traceOnSMIndicationUpdate __asm__("d_09cfcc74");
extern const char nameOnSMIndicationUpdate[] __asm__("s_0965e0a8");
extern const CHBTraceInfo traceOnSMSSettingsUpdate __asm__("d_09cfcc68");
extern const char nameOnSMSSettingsUpdate[] __asm__("s_0965e0e8");
extern const CHBTraceInfo traceOnSMStoragesUpdate __asm__("d_09cfcc5c");
extern const char nameOnSMStoragesUpdate[] __asm__("s_0965e128");
extern const CHBTraceInfo traceOnSMListUpdate __asm__("d_09cfcc50");
extern const char nameOnSMListUpdate[] __asm__("s_0965e168");
extern const CHBTraceInfo traceOnMicMuteOnOff __asm__("d_09cfcc44");
extern const char nameOnMicMuteOnOff[] __asm__("s_0965e1a4");
extern const CHBTraceInfo traceOnSwitchON __asm__("d_09cfcc38");
extern const char nameOnSwitchON[] __asm__("s_0965e1e0");
extern const CHBTraceInfo traceOnSwitchOFF __asm__("d_09cfcc2c");
extern const char nameOnSwitchOFF[] __asm__("s_0965e218");
extern const CHBTraceInfo traceOnSelectNetworkOperator __asm__("d_09cfcc20");
extern const char nameOnSelectNetworkOperator[] __asm__("s_0965e250");
extern const CHBTraceInfo traceOnReadIMEI __asm__("d_09cfcc14");
extern const char nameOnReadIMEI[] __asm__("s_0965e294");
extern const CHBTraceInfo traceOnReadSIMID __asm__("d_09cfcc08");
extern const char nameOnReadSIMID[] __asm__("s_0965e2cc");
extern const CHBTraceInfo traceOnGetPinCount __asm__("d_09cfcbfc");
extern const char nameOnGetPinCount[] __asm__("s_0965e304");
extern const CHBTraceInfo traceOnSetSimState __asm__("d_09cfcbf0");
extern const char nameOnSetSimState[] __asm__("s_0965e33c");
extern const CHBTraceInfo traceOnActiveConnectionEvaluatedUpdate __asm__("d_09cfcbe4");
extern const char nameOnActiveConnectionEvaluatedUpdate[] __asm__("s_0965e374");
extern const CHBTraceInfo traceOnReadOperatorList __asm__("d_09cfcbd8");
extern const char nameOnReadOperatorList[] __asm__("s_0965e3c0");
extern const CHBTraceInfo traceConvertToBTHSCallList __asm__("d_09cfcbcc");
extern const char nameConvertToBTHSCallList[] __asm__("s_0965e400");
extern const CHBTraceInfo traceConvertToBTHSCallDurationList __asm__("d_09cfcbc0");
extern const char nameConvertToBTHSCallDurationList[] __asm__("s_0965e440");
extern const CHBTraceInfo traceOnGetStates __asm__("d_09cfcbb4");
extern const char nameOnGetStates[] __asm__("s_0965e488");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09cfcba8");
extern const char nameProcessEvent[] __asm__("s_0965e4c0");
extern const CHBTraceInfo traceOnPbkGetBooks __asm__("d_09cfcb9c");
extern const char nameOnPbkGetBooks[] __asm__("s_0965e4f8");
extern const CHBTraceInfo traceOnPbkReadProperty __asm__("d_09cfcb90");
extern const char nameOnPbkReadProperty[] __asm__("s_0965e530");
extern const CHBTraceInfo traceOnPbkReadEntry __asm__("d_09cfcb84");
extern const char nameOnPbkReadEntry[] __asm__("s_0965e56c");
extern const CHBTraceInfo traceOnPbkDeleteEntry __asm__("d_09cfcb78");
extern const char nameOnPbkDeleteEntry[] __asm__("s_0965e5a8");
extern const CHBTraceInfo traceOnPbkDelete __asm__("d_09cfcb6c");
extern const char nameOnPbkDelete[] __asm__("s_0965e5e4");
extern const CHBTraceInfo traceOnRespAudio __asm__("d_09cfcb60");
extern const char nameOnRespAudio[] __asm__("s_0965e61c");
extern const CHBTraceInfo traceResponseServiceCode __asm__("d_09cfcb54");
extern const char nameResponseServiceCode[] __asm__("s_0965e654");
extern const CHBTraceInfo traceOnCallWaiting __asm__("d_09cfcb48");
extern const char nameOnCallWaiting[] __asm__("s_0965e694");
extern const CHBTraceInfo traceRequestCallWaitingFailed __asm__("d_09cfcb3c");
extern const char nameRequestCallWaitingFailed[] __asm__("s_0965e6cc");
extern const CHBTraceInfo traceResponseCallWaiting __asm__("d_09cfcb30");
extern const char nameResponseCallWaiting[] __asm__("s_0965e710");
extern const CHBTraceInfo traceOnCallForward __asm__("d_09cfcb24");
extern const char nameOnCallForward[] __asm__("s_0965e750");
extern const CHBTraceInfo traceResponseCallForward __asm__("d_09cfcb18");
extern const char nameResponseCallForward[] __asm__("s_0965e788");
extern const CHBTraceInfo traceOnCallBarring __asm__("d_09cfcb0c");
extern const char nameOnCallBarring[] __asm__("s_0965e7c8");
extern const CHBTraceInfo traceResponseFacilityLock __asm__("d_09cfcb00");
extern const char nameResponseFacilityLock[] __asm__("s_0965e800");
extern const CHBTraceInfo traceOnCLIR __asm__("d_09cfcaf4");
extern const char nameOnCLIR[] __asm__("s_0965e840");
extern const CHBTraceInfo traceResponseCLIR __asm__("d_09cfcae8");
extern const char nameResponseCLIR[] __asm__("s_0965e874");
extern const CHBTraceInfo traceOnSuppServiceResponseUpdate __asm__("d_09cfcadc");
extern const char nameOnSuppServiceResponseUpdate[] __asm__("s_0965e8ac");
extern const CHBTraceInfo traceOnEventBthsAvailable __asm__("d_09cfcad0");
extern const char nameOnEventBthsAvailable[] __asm__("s_0965e8f4");
extern const CHBTraceInfo traceOnBTDeviceAddressUpdate __asm__("d_09cfcac4");
extern const char nameOnBTDeviceAddressUpdate[] __asm__("s_0965e934");
extern const CHBTraceInfo traceResponseGetCradleCount __asm__("d_09cfcab8");
extern const char nameResponseGetCradleCount[] __asm__("s_0965e978");
extern const CHBTraceInfo traceResponseGetBthsInfo __asm__("d_09cfcaac");
extern const char nameResponseGetBthsInfo[] __asm__("s_0965e9bc");
extern const CHBTraceInfo traceNotifyOnSSResponses __asm__("d_09cfcaa0");
extern const char nameNotifyOnSSResponses[] __asm__("s_0965e9fc");
extern const CHBTraceInfo traceOnServiceCodeTypeUpdate __asm__("d_09cfca94");
extern const char nameOnServiceCodeTypeUpdate[] __asm__("s_0965ea3c");
extern const CHBTraceInfo traceOnPowerManagementStateUpdate __asm__("d_09cfca88");
extern const char nameOnPowerManagementStateUpdate[] __asm__("s_0965ea80");
extern const CHBTraceInfo traceOnMPYReplace __asm__("d_09cfca7c");
extern const char nameOnMPYReplace[] __asm__("s_0965eac8");
extern const CHBTraceInfo traceOnTelEmerNumsAttrUpdate __asm__("d_09cfca70");
extern const char nameOnTelEmerNumsAttrUpdate[] __asm__("s_0965eb00");
extern const CHBTraceInfo traceOnEventBthsAbort __asm__("d_09cfca64");
extern const char nameOnEventBthsAbort[] __asm__("s_0965eb44");
extern const CHBTraceInfo traceResponseChangeCode __asm__("d_09cfca58");
extern const char nameResponseChangeCode[] __asm__("s_0965eb80");

void staticInitBthsHmiCtrl(int initialize, int priority) __asm__("FUN_0882e184");

void staticInitBthsHmiCtrl(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCtor, nameCtor);
    if (int c = g)
        traceInfoInit(&traceDtor, nameDtor);
    if (int c = g)
        traceInfoInit(&traceRequestBthsHmiCtrlStartup, nameRequestBthsHmiCtrlStartup);
    if (int c = g)
        traceInfoInit(&traceRequestSwitchAudio, nameRequestSwitchAudio);
    if (int c = g)
        traceInfoInit(&traceOnEventVersion, nameOnEventVersion);
    if (int c = g)
        traceInfoInit(&traceUpdateHandsFreeMode, nameUpdateHandsFreeMode);
    if (int c = g)
        traceInfoInit(&traceOnDialNumber, nameOnDialNumber);
    if (int c = g)
        traceInfoInit(&traceOnHangupCall, nameOnHangupCall);
    if (int c = g)
        traceInfoInit(&traceOnAcceptCall, nameOnAcceptCall);
    if (int c = g)
        traceInfoInit(&traceOnPhoneEnable, nameOnPhoneEnable);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnChangeUnlockCode, nameOnChangeUnlockCode);
    if (int c = g)
        traceInfoInit(&traceOnSendDTMF, nameOnSendDTMF);
    if (int c = g)
        traceInfoInit(&traceOnHandsFreeOnOff, nameOnHandsFreeOnOff);
    if (int c = g)
        traceInfoInit(&traceOnGetPowerState, nameOnGetPowerState);
    if (int c = g)
        traceInfoInit(&traceOnMPYRelease, nameOnMPYRelease);
    if (int c = g)
        traceInfoInit(&traceOnResume, nameOnResume);
    if (int c = g)
        traceInfoInit(&traceOnHold, nameOnHold);
    if (int c = g)
        traceInfoInit(&traceOnMPYSwap, nameOnMPYSwap);
    if (int c = g)
        traceInfoInit(&traceOnMPYConference, nameOnMPYConference);
    if (int c = g)
        traceInfoInit(&traceOnSetCradleState, nameOnSetCradleState);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnLockState, nameOnLockState);
    if (int c = g)
        traceInfoInit(&traceOnSignalQuality, nameOnSignalQuality);
    if (int c = g)
        traceInfoInit(&traceOnRegisterState, nameOnRegisterState);
    if (int c = g)
        traceInfoInit(&traceOnGetNetworkOperator, nameOnGetNetworkOperator);
    if (int c = g)
        traceInfoInit(&traceOnGetCallList, nameOnGetCallList);
    if (int c = g)
        traceInfoInit(&traceOnGetHandsFree, nameOnGetHandsFree);
    if (int c = g)
        traceInfoInit(&traceOnGetActivationState, nameOnGetActivationState);
    if (int c = g)
        traceInfoInit(&traceOnGetNADState, nameOnGetNADState);
    if (int c = g)
        traceInfoInit(&traceOnGetNetworkIdentifiers, nameOnGetNetworkIdentifiers);
    if (int c = g)
        traceInfoInit(&traceOnGetDisconnectReason, nameOnGetDisconnectReason);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnGetMICMuteState, nameOnGetMICMuteState);
    if (int c = g)
        traceInfoInit(&traceOnGetCallDurationList, nameOnGetCallDurationList);
    if (int c = g)
        traceInfoInit(&traceOnActivationStateUpdate, nameOnActivationStateUpdate);
    if (int c = g)
        traceInfoInit(&traceOnNADStateUpdate, nameOnNADStateUpdate);
    if (int c = g)
        traceInfoInit(&traceOnLockStateUpdate, nameOnLockStateUpdate);
    if (int c = g)
        traceInfoInit(&traceOnSignalQualityUpdate, nameOnSignalQualityUpdate);
    if (int c = g)
        traceInfoInit(&traceOnRegisterStateUpdate, nameOnRegisterStateUpdate);
    if (int c = g)
        traceInfoInit(&traceOnNetworkProviderUpdate, nameOnNetworkProviderUpdate);
    if (int c = g)
        traceInfoInit(&traceOnNetworkTypeUpdate, nameOnNetworkTypeUpdate);
    if (int c = g)
        traceInfoInit(&traceOnNetworkIdentifiersUpdate, nameOnNetworkIdentifiersUpdate);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnCallListUpdate, nameOnCallListUpdate);
    if (int c = g)
        traceInfoInit(&traceOnDisconnectReasonUpdate, nameOnDisconnectReasonUpdate);
    if (int c = g)
        traceInfoInit(&traceOnHandsFreeModeUpdate, nameOnHandsFreeModeUpdate);
    if (int c = g)
        traceInfoInit(&traceOnMICMuteStateUpdate, nameOnMICMuteStateUpdate);
    if (int c = g)
        traceInfoInit(&traceOnCallDurationListUpdate, nameOnCallDurationListUpdate);
    if (int c = g)
        traceInfoInit(&traceResponseNetworkRegistration, nameResponseNetworkRegistration);
    if (int c = g)
        traceInfoInit(&traceResponseNetworkSearch, nameResponseNetworkSearch);
    if (int c = g)
        traceInfoInit(&traceResponseAbortNetworkSearch, nameResponseAbortNetworkSearch);
    if (int c = g)
        traceInfoInit(&traceResponseDialNumber, nameResponseDialNumber);
    if (int c = g)
        traceInfoInit(&traceResponseAcceptCall, nameResponseAcceptCall);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceResponseHangupCall, nameResponseHangupCall);
    if (int c = g)
        traceInfoInit(&traceResponseSwapCalls, nameResponseSwapCalls);
    if (int c = g)
        traceInfoInit(&traceResponseJoinCalls, nameResponseJoinCalls);
    if (int c = g)
        traceInfoInit(&traceResponseSplitCall, nameResponseSplitCall);
    if (int c = g)
        traceInfoInit(&traceResponsePhoneEnable, nameResponsePhoneEnable);
    if (int c = g)
        traceInfoInit(&traceResponseRestoreFactorySettings, nameResponseRestoreFactorySettings);
    if (int c = g)
        traceInfoInit(&traceResponseTelPower, nameResponseTelPower);
    if (int c = g)
        traceInfoInit(&traceResponseInvalidTelephony, nameResponseInvalidTelephony);
    if (int c = g)
        traceInfoInit(&traceOnSMIndicationUpdate, nameOnSMIndicationUpdate);
    if (int c = g)
        traceInfoInit(&traceOnSMSSettingsUpdate, nameOnSMSSettingsUpdate);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnSMStoragesUpdate, nameOnSMStoragesUpdate);
    if (int c = g)
        traceInfoInit(&traceOnSMListUpdate, nameOnSMListUpdate);
    if (int c = g)
        traceInfoInit(&traceOnMicMuteOnOff, nameOnMicMuteOnOff);
    if (int c = g)
        traceInfoInit(&traceOnSwitchON, nameOnSwitchON);
    if (int c = g)
        traceInfoInit(&traceOnSwitchOFF, nameOnSwitchOFF);
    if (int c = g)
        traceInfoInit(&traceOnSelectNetworkOperator, nameOnSelectNetworkOperator);
    if (int c = g)
        traceInfoInit(&traceOnReadIMEI, nameOnReadIMEI);
    if (int c = g)
        traceInfoInit(&traceOnReadSIMID, nameOnReadSIMID);
    if (int c = g)
        traceInfoInit(&traceOnGetPinCount, nameOnGetPinCount);
    if (int c = g)
        traceInfoInit(&traceOnSetSimState, nameOnSetSimState);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnActiveConnectionEvaluatedUpdate, nameOnActiveConnectionEvaluatedUpdate);
    if (int c = g)
        traceInfoInit(&traceOnReadOperatorList, nameOnReadOperatorList);
    if (int c = g)
        traceInfoInit(&traceConvertToBTHSCallList, nameConvertToBTHSCallList);
    if (int c = g)
        traceInfoInit(&traceConvertToBTHSCallDurationList, nameConvertToBTHSCallDurationList);
    if (int c = g)
        traceInfoInit(&traceOnGetStates, nameOnGetStates);
    if (int c = g)
        traceInfoInit(&traceProcessEvent, nameProcessEvent);
    if (int c = g)
        traceInfoInit(&traceOnPbkGetBooks, nameOnPbkGetBooks);
    if (int c = g)
        traceInfoInit(&traceOnPbkReadProperty, nameOnPbkReadProperty);
    if (int c = g)
        traceInfoInit(&traceOnPbkReadEntry, nameOnPbkReadEntry);
    if (int c = g)
        traceInfoInit(&traceOnPbkDeleteEntry, nameOnPbkDeleteEntry);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnPbkDelete, nameOnPbkDelete);
    if (int c = g)
        traceInfoInit(&traceOnRespAudio, nameOnRespAudio);
    if (int c = g)
        traceInfoInit(&traceResponseServiceCode, nameResponseServiceCode);
    if (int c = g)
        traceInfoInit(&traceOnCallWaiting, nameOnCallWaiting);
    if (int c = g)
        traceInfoInit(&traceRequestCallWaitingFailed, nameRequestCallWaitingFailed);
    if (int c = g)
        traceInfoInit(&traceResponseCallWaiting, nameResponseCallWaiting);
    if (int c = g)
        traceInfoInit(&traceOnCallForward, nameOnCallForward);
    if (int c = g)
        traceInfoInit(&traceResponseCallForward, nameResponseCallForward);
    if (int c = g)
        traceInfoInit(&traceOnCallBarring, nameOnCallBarring);
    if (int c = g)
        traceInfoInit(&traceResponseFacilityLock, nameResponseFacilityLock);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnCLIR, nameOnCLIR);
    if (int c = g)
        traceInfoInit(&traceResponseCLIR, nameResponseCLIR);
    if (int c = g)
        traceInfoInit(&traceOnSuppServiceResponseUpdate, nameOnSuppServiceResponseUpdate);
    if (int c = g)
        traceInfoInit(&traceOnEventBthsAvailable, nameOnEventBthsAvailable);
    if (int c = g)
        traceInfoInit(&traceOnBTDeviceAddressUpdate, nameOnBTDeviceAddressUpdate);
    if (int c = g)
        traceInfoInit(&traceResponseGetCradleCount, nameResponseGetCradleCount);
    if (int c = g)
        traceInfoInit(&traceResponseGetBthsInfo, nameResponseGetBthsInfo);
    if (int c = g)
        traceInfoInit(&traceNotifyOnSSResponses, nameNotifyOnSSResponses);
    if (int c = g)
        traceInfoInit(&traceOnServiceCodeTypeUpdate, nameOnServiceCodeTypeUpdate);
    if (int c = g)
        traceInfoInit(&traceOnPowerManagementStateUpdate, nameOnPowerManagementStateUpdate);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceOnMPYReplace, nameOnMPYReplace);
    if (int c = g)
        traceInfoInit(&traceOnTelEmerNumsAttrUpdate, nameOnTelEmerNumsAttrUpdate);
    if (int c = g)
        traceInfoInit(&traceOnEventBthsAbort, nameOnEventBthsAbort);
    if (int c = g)
        traceInfoInit(&traceResponseChangeCode, nameResponseChangeCode);
    if (int c = g)
        constructEvent(&supplementaryServiceEvent, 1, 0);
    if (int c = g) {
        constructString(&supplementaryServiceNames[0], nameSsClir);
        constructString(&supplementaryServiceNames[1], nameSsCallWaiting);
        constructString(&supplementaryServiceNames[2], nameSsCallForward);
        constructString(&supplementaryServiceNames[3], nameSsFacilityLock);
    }
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g) {
        CHBString *text = supplementaryServiceNames + 4;
        for (;;) {
            if (text == supplementaryServiceNames)
                break;
            --text;
            destroyString(text);
        }
    }
    k = 0xffff;
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        destroyEvent(&supplementaryServiceEvent);
    if (int c = g)
        traceInfoFini(&traceResponseChangeCode);
    if (int c = g)
        traceInfoFini(&traceOnEventBthsAbort);
    if (int c = g)
        traceInfoFini(&traceOnTelEmerNumsAttrUpdate);
    if (int c = g)
        traceInfoFini(&traceOnMPYReplace);
    if (int c = g)
        traceInfoFini(&traceOnPowerManagementStateUpdate);
    if (int c = g)
        traceInfoFini(&traceOnServiceCodeTypeUpdate);
    if (int c = g)
        traceInfoFini(&traceNotifyOnSSResponses);
    if (int c = g)
        traceInfoFini(&traceResponseGetBthsInfo);
    if (int c = g)
        traceInfoFini(&traceResponseGetCradleCount);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnBTDeviceAddressUpdate);
    if (int c = g)
        traceInfoFini(&traceOnEventBthsAvailable);
    if (int c = g)
        traceInfoFini(&traceOnSuppServiceResponseUpdate);
    if (int c = g)
        traceInfoFini(&traceResponseCLIR);
    if (int c = g)
        traceInfoFini(&traceOnCLIR);
    if (int c = g)
        traceInfoFini(&traceResponseFacilityLock);
    if (int c = g)
        traceInfoFini(&traceOnCallBarring);
    if (int c = g)
        traceInfoFini(&traceResponseCallForward);
    if (int c = g)
        traceInfoFini(&traceOnCallForward);
    if (int c = g)
        traceInfoFini(&traceResponseCallWaiting);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestCallWaitingFailed);
    if (int c = g)
        traceInfoFini(&traceOnCallWaiting);
    if (int c = g)
        traceInfoFini(&traceResponseServiceCode);
    if (int c = g)
        traceInfoFini(&traceOnRespAudio);
    if (int c = g)
        traceInfoFini(&traceOnPbkDelete);
    if (int c = g)
        traceInfoFini(&traceOnPbkDeleteEntry);
    if (int c = g)
        traceInfoFini(&traceOnPbkReadEntry);
    if (int c = g)
        traceInfoFini(&traceOnPbkReadProperty);
    if (int c = g)
        traceInfoFini(&traceOnPbkGetBooks);
    if (int c = g)
        traceInfoFini(&traceProcessEvent);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnGetStates);
    if (int c = g)
        traceInfoFini(&traceConvertToBTHSCallDurationList);
    if (int c = g)
        traceInfoFini(&traceConvertToBTHSCallList);
    if (int c = g)
        traceInfoFini(&traceOnReadOperatorList);
    if (int c = g)
        traceInfoFini(&traceOnActiveConnectionEvaluatedUpdate);
    if (int c = g)
        traceInfoFini(&traceOnSetSimState);
    if (int c = g)
        traceInfoFini(&traceOnGetPinCount);
    if (int c = g)
        traceInfoFini(&traceOnReadSIMID);
    if (int c = g)
        traceInfoFini(&traceOnReadIMEI);
    if (int c = g)
        traceInfoFini(&traceOnSelectNetworkOperator);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnSwitchOFF);
    if (int c = g)
        traceInfoFini(&traceOnSwitchON);
    if (int c = g)
        traceInfoFini(&traceOnMicMuteOnOff);
    if (int c = g)
        traceInfoFini(&traceOnSMListUpdate);
    if (int c = g)
        traceInfoFini(&traceOnSMStoragesUpdate);
    if (int c = g)
        traceInfoFini(&traceOnSMSSettingsUpdate);
    if (int c = g)
        traceInfoFini(&traceOnSMIndicationUpdate);
    if (int c = g)
        traceInfoFini(&traceResponseInvalidTelephony);
    if (int c = g)
        traceInfoFini(&traceResponseTelPower);
    if (int c = g)
        traceInfoFini(&traceResponseRestoreFactorySettings);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceResponsePhoneEnable);
    if (int c = g)
        traceInfoFini(&traceResponseSplitCall);
    if (int c = g)
        traceInfoFini(&traceResponseJoinCalls);
    if (int c = g)
        traceInfoFini(&traceResponseSwapCalls);
    if (int c = g)
        traceInfoFini(&traceResponseHangupCall);
    if (int c = g)
        traceInfoFini(&traceResponseAcceptCall);
    if (int c = g)
        traceInfoFini(&traceResponseDialNumber);
    if (int c = g)
        traceInfoFini(&traceResponseAbortNetworkSearch);
    if (int c = g)
        traceInfoFini(&traceResponseNetworkSearch);
    if (int c = g)
        traceInfoFini(&traceResponseNetworkRegistration);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnCallDurationListUpdate);
    if (int c = g)
        traceInfoFini(&traceOnMICMuteStateUpdate);
    if (int c = g)
        traceInfoFini(&traceOnHandsFreeModeUpdate);
    if (int c = g)
        traceInfoFini(&traceOnDisconnectReasonUpdate);
    if (int c = g)
        traceInfoFini(&traceOnCallListUpdate);
    if (int c = g)
        traceInfoFini(&traceOnNetworkIdentifiersUpdate);
    if (int c = g)
        traceInfoFini(&traceOnNetworkTypeUpdate);
    if (int c = g)
        traceInfoFini(&traceOnNetworkProviderUpdate);
    if (int c = g)
        traceInfoFini(&traceOnRegisterStateUpdate);
    if (int c = g)
        traceInfoFini(&traceOnSignalQualityUpdate);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnLockStateUpdate);
    if (int c = g)
        traceInfoFini(&traceOnNADStateUpdate);
    if (int c = g)
        traceInfoFini(&traceOnActivationStateUpdate);
    if (int c = g)
        traceInfoFini(&traceOnGetCallDurationList);
    if (int c = g)
        traceInfoFini(&traceOnGetMICMuteState);
    if (int c = g)
        traceInfoFini(&traceOnGetDisconnectReason);
    if (int c = g)
        traceInfoFini(&traceOnGetNetworkIdentifiers);
    if (int c = g)
        traceInfoFini(&traceOnGetNADState);
    if (int c = g)
        traceInfoFini(&traceOnGetActivationState);
    if (int c = g)
        traceInfoFini(&traceOnGetHandsFree);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnGetCallList);
    if (int c = g)
        traceInfoFini(&traceOnGetNetworkOperator);
    if (int c = g)
        traceInfoFini(&traceOnRegisterState);
    if (int c = g)
        traceInfoFini(&traceOnSignalQuality);
    if (int c = g)
        traceInfoFini(&traceOnLockState);
    if (int c = g)
        traceInfoFini(&traceOnSetCradleState);
    if (int c = g)
        traceInfoFini(&traceOnMPYConference);
    if (int c = g)
        traceInfoFini(&traceOnMPYSwap);
    if (int c = g)
        traceInfoFini(&traceOnHold);
    if (int c = g)
        traceInfoFini(&traceOnResume);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnMPYRelease);
    if (int c = g)
        traceInfoFini(&traceOnGetPowerState);
    if (int c = g)
        traceInfoFini(&traceOnHandsFreeOnOff);
    if (int c = g)
        traceInfoFini(&traceOnSendDTMF);
    if (int c = g)
        traceInfoFini(&traceOnChangeUnlockCode);
    if (int c = g)
        traceInfoFini(&traceOnPhoneEnable);
    if (int c = g)
        traceInfoFini(&traceOnAcceptCall);
    if (int c = g)
        traceInfoFini(&traceOnHangupCall);
    if (int c = g)
        traceInfoFini(&traceOnDialNumber);
    if (int c = g)
        traceInfoFini(&traceUpdateHandsFreeMode);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnEventVersion);
    if (int c = g)
        traceInfoFini(&traceRequestSwitchAudio);
    if (int c = g)
        traceInfoFini(&traceRequestBthsHmiCtrlStartup);
    if (int c = g)
        traceInfoFini(&traceDtor);
    if (int c = g)
        traceInfoFini(&traceCtor);
}
