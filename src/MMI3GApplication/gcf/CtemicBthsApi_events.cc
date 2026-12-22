/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceEventDevicePowerOff __asm__("d_09d783a8");
extern const CHBTraceInfo traceEventLanguage __asm__("d_09d783f0");
extern const CHBTraceInfo traceEventServiceData __asm__("d_09d786cc");
extern const CHBTraceInfo traceEventMicMuteState __asm__("d_09d7890c");
extern const CHBTraceInfo traceEventSmsStorage __asm__("d_09d78930");
extern const CHBTraceInfo traceEventSmsReceived __asm__("d_09d7893c");
extern const CHBTraceInfo traceEventSourceSelection __asm__("d_09d78a2c");
extern const CHBTraceInfo traceEventDimming __asm__("d_09d78a50");
extern const CHBTraceInfo traceEventLocateHandset __asm__("d_09d78a5c");
extern const CHBTraceInfo traceEventSignalQuality __asm__("d_09d78a80");
extern const CHBTraceInfo traceEventRegisterState __asm__("d_09d78a8c");
extern const CHBTraceInfo traceEventLockState __asm__("d_09d78a98");
extern const CHBTraceInfo traceEventNetworkOperator __asm__("d_09d78ab0");
extern const CHBTraceInfo traceAppendModemReady __asm__("d_09d78abc");
extern const CHBTraceInfo traceEventHandsFreeMode __asm__("d_09d78ac8");

extern const char sLockState[] __asm__("s_09962b64");
extern const char sLockstateUnlocked[] __asm__("s_09962b70");
extern const char sLockstatePin[] __asm__("s_09962b84");
extern const char sLockstatePin2[] __asm__("s_09962b94");
extern const char sLockstatePuk[] __asm__("s_09962ba4");
extern const char sLockstatePuk2[] __asm__("s_09962bb4");
extern const char sLockstatePukBlocked[] __asm__("s_09962bc4");
extern const char sLockstatePuk2Blocked[] __asm__("s_09962bdc");
extern const char sLockstateNoSim[] __asm__("s_09962bf4");
extern const char sLockstateInProcess[] __asm__("s_09962c08");
extern const char sLockstateSimInProcess[] __asm__("s_09962c20");
extern const char sLockstateUndefined[] __asm__("s_09962c3c");
extern const char sState[] __asm__("s_09963230");
extern const char sMode[] __asm__("s_099637ec");
extern const char sCode[] __asm__("s_09963838");
extern const char sName[] __asm__("s_09963ba4");
extern const char sHandsfreeOn[] __asm__("s_09963eb8");
extern const char sHandsfreeOff[] __asm__("s_09963ec8");
extern const char sMicMuteOn[] __asm__("s_09963fe0");
extern const char sMicMuteOff[] __asm__("s_09963fec");
extern const char sIndex[] __asm__("s_099646e4");
extern const char sRssi[] __asm__("s_09964a80");
extern const char sBer[] __asm__("d_09964a88");
extern const char sRegisterState[] __asm__("s_09964ac8");
extern const char sPowerState[] __asm__("s_09964b4c");
extern const char sBtaMode[] __asm__("s_09964b58");
extern const char sModemReady[] __asm__("s_09964b64");
extern const char sModemReadyOn[] __asm__("s_09964b70");
extern const char sModemReadyOff[] __asm__("s_09964b80");
extern const char sShortName[] __asm__("s_09964bcc");
extern const char sStorage[] __asm__("s_09964d28");
extern const char sEventUssd[] __asm__("s_09966200");
extern const char sEventUSSDDontGotAGcfStruct[] __asm__("s_09966210");
extern const char sEventUSSDErrorAppendingUssdState[] __asm__("s_09966244");
extern const char sData[] __asm__("s_0996627c");
extern const char sEventUSSDErrorAppendingUssdData[] __asm__("s_09966284");
extern const char sUsed[] __asm__("s_0996674c");
extern const char sTotal[] __asm__("s_09966754");
extern const char sEventHandsfree[] __asm__("s_09967eb0");
extern const char sEventHandsFreeDontGotAGcfStruct[] __asm__("s_09967ec4");
extern const char sEventHandsFreeErrorAppendingData[] __asm__("s_09967efc");
extern const char sEventMicMute[] __asm__("s_09967f34");
extern const char sEventMicMuteDontGotAGcfStruct[] __asm__("s_09967f48");
extern const char sEventMicMuteErrorAppendingData[] __asm__("s_09967f80");
extern const char sEventRegisterStateRegstateUnknownIsIgnoredAndWill[] __asm__("s_09967fb4");
extern const char sEventRegisterstate[] __asm__("s_0996800c");
extern const char sEventRegisterStateDontGotAGcfStruct[] __asm__("s_09968024");
extern const char sEventRegisterStateErrorAppendingRegisterstateState[] __asm__("s_09968060");
extern const char sEventLockstate[] __asm__("s_099680ac");
extern const char sEventLockStateDontGotAGcfStruct[] __asm__("s_099680c0");
extern const char sEventLockStateErrorAppendingData[] __asm__("s_099680f8");
extern const char sEventSignalquality[] __asm__("s_099681b4");
extern const char sEventSignalQualityDontGotAGcfStruct[] __asm__("s_099681cc");
extern const char sEventSignalQualityErrorAppendingData[] __asm__("s_09968208");
extern const char sEventPowerstate[] __asm__("s_09968244");
extern const char sEventPowerStateDontGotAGcfStruct[] __asm__("s_09968258");
extern const char sEventPowerStateErrorAppendingData[] __asm__("s_09968294");
extern const char sEventNetworkoperator[] __asm__("s_099682cc");
extern const char sEventNetworkOperatorDontGotAGcfStruct[] __asm__("s_099682e4");
extern const char sEventNetworkOperatorErrorAppendingData[] __asm__("s_09968324");
extern const char sEventLocatehandset[] __asm__("s_0996852c");
extern const char sEventLocateHandsetDontGotAGcfStruct[] __asm__("s_09968544");
extern const char sLocatehandsetOn[] __asm__("s_09968580");
extern const char sLocatehandsetOff[] __asm__("s_09968594");
extern const char sLocate[] __asm__("s_099685a8");
extern const char sEventLocateHandsetErrorAppendingData[] __asm__("s_099685b0");
extern const char sEventDimming[] __asm__("s_099685ec");
extern const char sEventDimmingDontGotAGcfStruct[] __asm__("s_099685fc");
extern const char sPcmSensor[] __asm__("s_09968634");
extern const char sCombiSensor[] __asm__("s_09968640");
extern const char sSunSensor[] __asm__("s_09968650");
extern const char sPwm[] __asm__("d_0996865c");
extern const char sEventDimmingErrorAppendingData[] __asm__("s_09968660");
extern const char sSourceSelection[] __asm__("s_099686dc");
extern const char sSselSim[] __asm__("s_099686f0");
extern const char sSselTelephone[] __asm__("s_099686fc");
extern const char sSselSimandtel[] __asm__("s_0996870c");
extern const char sSselVcard[] __asm__("s_0996871c");
extern const char sSselVcardandsim[] __asm__("s_09968728");
extern const char sSselVcardandtel[] __asm__("s_0996873c");
extern const char sSselVcardandsimandtel[] __asm__("s_09968750");
extern const char sSselNone[] __asm__("s_09968768");
extern const char sEventSourceselection[] __asm__("s_099687b4");
extern const char sEventSourceSelectionDontGotAGcfStruct[] __asm__("s_099687cc");
extern const char sEventSourceSelectionErrorAppendingData[] __asm__("s_0996880c");
extern const char sEventSmsReceived[] __asm__("s_09968848");
extern const char sEventSMSReceivedDontGotAGcfStruct[] __asm__("s_09968860");
extern const char sEventSMSReceivedErrorAppendingData[] __asm__("s_0996888c");
extern const char sEventSmsStorageprop[] __asm__("s_099688b8");
extern const char sEventSMSStoragePropDontGotAGcfStruct[] __asm__("s_099688d0");
extern const char sMemId[] __asm__("s_09968900");
extern const char sEventSMSStoragePropErrorAppendingData[] __asm__("s_09968908");
extern const char sEventLanguange[] __asm__("s_09968934");
extern const char sEventLanguageDontGotAGcfStruct[] __asm__("s_09968948");
extern const char sLanguage[] __asm__("s_09968980");
extern const char sEventLanguageErrorAppendingData[] __asm__("s_0996898c");
extern const char sEventDevicePowerOff[] __asm__("s_099689c4");
extern const char sEventDevicePowerOffDontGotAGcfStruct[] __asm__("s_099689e0");

int CtemicBthsApi::eventServiceData(int state, const CHBString &text)
{
    CHBTrace trace(&traceEventServiceData);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventUssd);
    if (!gcf)
        trace.error(sEventUSSDDontGotAGcfStruct);
    else if (GCFStruct_AppendIdentFV(gcf, sState, bthsEnumName(bthsUssdStateNames, state)))
        trace.error(sEventUSSDErrorAppendingUssdState);
    else if (GCFStruct_AppendStringFV(gcf, sData, text.c_str()))
        trace.error(sEventUSSDErrorAppendingUssdData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventHandsFreeMode(int mode)
{
    CHBTrace trace(&traceEventHandsFreeMode);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventHandsfree);
    if (!gcf)
        trace.error(sEventHandsFreeDontGotAGcfStruct);
    else {
        int error = 1;
        switch (mode) {
        case 0:
            error = GCFStruct_AppendIdentFV(gcf, sMode, sHandsfreeOn);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sMode, sHandsfreeOff);
            break;
        }
        if (error)
            trace.error(sEventHandsFreeErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventMicMuteState(int state)
{
    CHBTrace trace(&traceEventMicMuteState);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventMicMute);
    if (!gcf)
        trace.error(sEventMicMuteDontGotAGcfStruct);
    else {
        int error = 1;
        switch (state) {
        case 0:
            error = GCFStruct_AppendIdentFV(gcf, sMode, sMicMuteOn);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sMode, sMicMuteOff);
            break;
        }
        if (error)
            trace.error(sEventMicMuteErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventRegisterState(int state)
{
    CHBTrace trace(&traceEventRegisterState);
    if (state == 0) {
        trace.error(sEventRegisterStateRegstateUnknownIsIgnoredAndWill);
        return 1;
    }
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventRegisterstate);
    if (!gcf)
        trace.error(sEventRegisterStateDontGotAGcfStruct);
    else if (GCFStruct_AppendIdentFV(gcf, sRegisterState, bthsEnumName(bthsRegisterStateNames, state)))
        trace.error(sEventRegisterStateErrorAppendingRegisterstateState);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventLockState(int state)
{
    CHBTrace trace(&traceEventLockState);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventLockstate);
    if (!gcf)
        trace.error(sEventLockStateDontGotAGcfStruct);
    else {
        int error = 1;
        switch (state) {
        case 0:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstateUnlocked);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstatePin);
            break;
        case 2:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstatePin2);
            break;
        case 3:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstatePuk);
            break;
        case 4:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstatePuk2);
            break;
        case 5:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstatePukBlocked);
            break;
        case 6:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstatePuk2Blocked);
            break;
        case 8:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstateNoSim);
            break;
        case 11:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstateInProcess);
            break;
        case 15:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstateSimInProcess);
            break;
        case 7:
        case 9:
        case 10:
        case 18:
            error = GCFStruct_AppendIdentFV(gcf, sLockState, sLockstateUndefined);
            break;
        }
        if (error)
            trace.error(sEventLockStateErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSignalQuality(int quality, int ber)
{
    CHBTrace trace(&traceEventSignalQuality);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventSignalquality);
    if (!gcf)
        trace.error(sEventSignalQualityDontGotAGcfStruct);
    else if (GCFStruct_AppendIntFV(gcf, sRssi, quality) || GCFStruct_AppendIntFV(gcf, sBer, ber))
        trace.error(sEventSignalQualityErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

static inline int appendModemReady(GCFStruct *gcf, int ready)
{
    if (ready == 1)
        return GCFStruct_AppendIdentFV(gcf, sModemReady, sModemReadyOn);
    return GCFStruct_AppendIdentFV(gcf, sModemReady, sModemReadyOff);
}

int CtemicBthsApi::eventPowerState(int state, int btaMode, int modemReady)
{
    CHBTrace trace(&traceAppendModemReady);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventPowerstate);
    if (!gcf)
        trace.error(sEventPowerStateDontGotAGcfStruct);
    else {
        int known = (state <= 9) & (btaMode <= 4);
        if (!known
            || GCFStruct_AppendIdentFV(gcf, sPowerState, bthsPowerStateNames[state])
            || GCFStruct_AppendIdentFV(gcf, sBtaMode, bthsBtaModeNames[btaMode])
            || appendModemReady(gcf, modemReady))
            trace.error(sEventPowerStateErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventNetworkOperator(const char *code, const char *name, const char *shortName, int mode)
{
    CHBTrace trace(&traceEventNetworkOperator);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventNetworkoperator);
    if (!gcf)
        trace.error(sEventNetworkOperatorDontGotAGcfStruct);
    else if (GCFStruct_AppendStringFV(gcf, sCode, code) || GCFStruct_AppendStringFV(gcf, sName, name)
             || GCFStruct_AppendStringFV(gcf, sShortName, shortName)
             || GCFStruct_AppendIdentFV(gcf, sMode, bthsSelectNetworkNames[mode]))
        trace.error(sEventNetworkOperatorErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventLocateHandset(int on)
{
    CHBTrace trace(&traceEventLocateHandset);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventLocatehandset);
    if (!gcf)
        trace.error(sEventLocateHandsetDontGotAGcfStruct);
    else if (GCFStruct_AppendIdentFV(gcf, sLocate, on ? sLocatehandsetOn : sLocatehandsetOff))
        trace.error(sEventLocateHandsetErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventDimming(int pcmSensor, int combiSensor, int sunSensor, int pwm)
{
    CHBTrace trace(&traceEventDimming);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventDimming);
    if (!gcf)
        trace.error(sEventDimmingDontGotAGcfStruct);
    else if (GCFStruct_AppendIntFV(gcf, sPcmSensor, pcmSensor) || GCFStruct_AppendIntFV(gcf, sCombiSensor, combiSensor)
             || GCFStruct_AppendIntFV(gcf, sSunSensor, sunSensor) || GCFStruct_AppendIntFV(gcf, sPwm, pwm))
        trace.error(sEventDimmingErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSourceSelection(int source)
{
    CHBTrace trace(&traceEventSourceSelection);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventSourceselection);
    if (!gcf)
        trace.error(sEventSourceSelectionDontGotAGcfStruct);
    else {
        int error = 1;
        switch (source) {
        case 0:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselSim);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselTelephone);
            break;
        case 2:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselSimandtel);
            break;
        case 3:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselVcard);
            break;
        case 4:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselVcardandsim);
            break;
        case 5:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselVcardandtel);
            break;
        case 6:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselVcardandsimandtel);
            break;
        case 7:
            error = GCFStruct_AppendIdentFV(gcf, sSourceSelection, sSselNone);
            break;
        }
        if (error)
            trace.error(sEventSourceSelectionErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSmsReceived(int index, int storage)
{
    CHBTrace trace(&traceEventSmsReceived);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventSmsReceived);
    if (!gcf)
        trace.error(sEventSMSReceivedDontGotAGcfStruct);
    else if (GCFStruct_AppendIntFV(gcf, sIndex, index)
             || GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage)))
        trace.error(sEventSMSReceivedErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventSmsStorage(const SApiSmsStorage &storage)
{
    CHBTrace trace(&traceEventSmsStorage);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventSmsStorageprop);
    if (!gcf)
        trace.error(sEventSMSStoragePropDontGotAGcfStruct);
    else if (GCFStruct_AppendIdentFV(gcf, sStorage, bthsEnumName(bthsSmsStorageNames, storage.storage))
             || GCFStruct_AppendIdentFV(gcf, sMemId, bthsEnumName(bthsSmsMemoryNames, storage.memId))
             || GCFStruct_AppendIntFV(gcf, sUsed, storage.used) || GCFStruct_AppendIntFV(gcf, sTotal, storage.total))
        trace.error(sEventSMSStoragePropErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventLanguage(const CHBString &language)
{
    CHBTrace trace(&traceEventLanguage);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventLanguange);
    if (!gcf)
        trace.error(sEventLanguageDontGotAGcfStruct);
    else if (GCFStruct_AppendStringFV(gcf, sLanguage, language.c_str()))
        trace.error(sEventLanguageErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventDevicePowerOff()
{
    CHBTrace trace(&traceEventDevicePowerOff);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventDevicePowerOff);
    if (gcf)
        return sendGCF(&gcf);
    trace.error(sEventDevicePowerOffDontGotAGcfStruct);
    freeGCF(&gcf);
    return 0;
}
