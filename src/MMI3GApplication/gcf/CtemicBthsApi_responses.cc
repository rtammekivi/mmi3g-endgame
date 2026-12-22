/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceRespReadSIMID __asm__("d_09d7887c");
extern const CHBTraceInfo traceRespReadIMSI __asm__("d_09d78888");
extern const CHBTraceInfo traceRespGetSourceSelection __asm__("d_09d78a38");
extern const CHBTraceInfo traceRespGetHandsFree __asm__("d_09d78b28");
extern const CHBTraceInfo traceRespGetNetworkOperator __asm__("d_09d78b34");
extern const CHBTraceInfo traceAppendModemReady __asm__("d_09d78b40");
extern const CHBTraceInfo traceRespRegisterState __asm__("d_09d78b88");
extern const CHBTraceInfo traceRespSignalQuality __asm__("d_09d78b94");
extern const CHBTraceInfo traceRespMissedCallsReset __asm__("d_09d78ca8");

extern const char sRegstateHome[] __asm__("s_09961514");
extern const char sRegstateRoaming[] __asm__("s_09961524");
extern const char sRegstateSearching[] __asm__("s_09961538");
extern const char sRegstateNotRegistered[] __asm__("s_0996154c");
extern const char sRegstateDenied[] __asm__("s_09961564");
extern const char sRegstateUnknown[] __asm__("s_09961574");
extern const char sResult[] __asm__("s_099627d4");
extern const char sEventSIMID[] __asm__("s_099635f8");
extern const char sEventSimid[] __asm__("s_09963614");
extern const char sSimId[] __asm__("s_09963624");
extern const char sRespReadSIMIDErrorAppendingData[] __asm__("s_0996362c");
extern const char sRespReadSIMIDErrorAppendingResult[] __asm__("s_09963664");
extern const char sEventIMSI[] __asm__("s_0996370c");
extern const char sEventImsi[] __asm__("s_09963728");
extern const char sImsi[] __asm__("s_09963738");
extern const char sRespReadIMSIErrorAppendingData[] __asm__("s_09963740");
extern const char sRespReadIMSIErrorAppendingResult[] __asm__("s_09963774");
extern const char sMode[] __asm__("s_099637ec");
extern const char sCode[] __asm__("s_09963838");
extern const char sCount[] __asm__("s_09963ae8");
extern const char sName[] __asm__("s_09963ba4");
extern const char sHandsfreeOn[] __asm__("s_09963eb8");
extern const char sHandsfreeOff[] __asm__("s_09963ec8");
extern const char sReset[] __asm__("s_09964818");
extern const char sRespMissedCallsResetDontGotAGcfStruct[] __asm__("s_099648a8");
extern const char sRespMissedCallsResetErrorAppendingData[] __asm__("s_099648e8");
extern const char sRssi[] __asm__("s_09964a80");
extern const char sBer[] __asm__("d_09964a88");
extern const char sRespSignalQualityErrorAppendingData[] __asm__("s_09964a8c");
extern const char sRegisterState[] __asm__("s_09964ac8");
extern const char sRespRegisterStateErrorAppendingData[] __asm__("s_09964ad8");
extern const char sRespGetHandsFreeErrorAppendingData[] __asm__("s_09964b14");
extern const char sPowerState[] __asm__("s_09964b4c");
extern const char sBtaMode[] __asm__("s_09964b58");
extern const char sModemReady[] __asm__("s_09964b64");
extern const char sModemReadyOn[] __asm__("s_09964b70");
extern const char sModemReadyOff[] __asm__("s_09964b80");
extern const char sRespGetPowerStateErrorAppendingData[] __asm__("s_09964b90");
extern const char sShortName[] __asm__("s_09964bcc");
extern const char sRespGetNetworkOperatorErrorAppendingData[] __asm__("s_09964bd8");
extern const char sRespGetLocateHandsetDontGotAGcfStruct[] __asm__("s_099684b0");
extern const char sRespGetLocateHandsetErrorAppendingData[] __asm__("s_099684f0");
extern const char sSourceSelection[] __asm__("s_099686dc");
extern const char sSselSim[] __asm__("s_099686f0");
extern const char sSselTelephone[] __asm__("s_099686fc");
extern const char sSselSimandtel[] __asm__("s_0996870c");
extern const char sSselVcard[] __asm__("s_0996871c");
extern const char sSselVcardandsim[] __asm__("s_09968728");
extern const char sSselVcardandtel[] __asm__("s_0996873c");
extern const char sSselVcardandsimandtel[] __asm__("s_09968750");
extern const char sSselNone[] __asm__("s_09968768");
extern const char sRespGetSourceSelectionErrorAppendingData[] __asm__("s_09968774");

int CtemicBthsApi::respReadSIMID(const char *simId, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    CHBTrace trace(&traceRespReadSIMID);
    GCFStruct *gcf = 0;
    if (!ref) {
        trace.info(sEventSIMID);
        gcf = createEvent(m_service.c_str(), sEventSimid);
    } else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sSimId, simId)) {
            trace.error(sRespReadSIMIDErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespReadSIMIDErrorAppendingResult);
                    ok = 0;
                }
            }
        }
        if (ok)
            ok = sendGCF(&gcf);
        else
            freeGCF(&gcf);
    }
    return ok;
}

int CtemicBthsApi::respReadIMSI(const char *imsi, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    CHBTrace trace(&traceRespReadIMSI);
    GCFStruct *gcf = 0;
    if (!ref) {
        trace.info(sEventIMSI);
        gcf = createEvent(m_service.c_str(), sEventImsi);
    } else
        gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sImsi, imsi)) {
            trace.error(sRespReadIMSIErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespReadIMSIErrorAppendingResult);
                    ok = 0;
                }
            }
        }
        if (ok)
            ok = sendGCF(&gcf);
        else
            freeGCF(&gcf);
    }
    return ok;
}

int CtemicBthsApi::respMissedCallsReset(int reset, int count, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespMissedCallsReset);
    gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespMissedCallsResetDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIntFV(gcf, sReset, reset) || GCFStruct_AppendIntFV(gcf, sCount, count)) {
            trace.error(sRespMissedCallsResetErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespMissedCallsResetErrorAppendingData);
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

int CtemicBthsApi::respSignalQuality(int quality, int ber, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespSignalQuality);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_AppendIntFV(gcf, sRssi, quality) || GCFStruct_AppendIntFV(gcf, sBer, ber)
            || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
            trace.error(sRespSignalQualityErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respRegisterState(int state, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespRegisterState);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        int error;
        switch (state) {
        case 2:
            error = GCFStruct_AppendIdentFV(gcf, sRegisterState, sRegstateHome);
            break;
        case 5:
            error = GCFStruct_AppendIdentFV(gcf, sRegisterState, sRegstateRoaming);
            break;
        case 3:
            error = GCFStruct_AppendIdentFV(gcf, sRegisterState, sRegstateSearching);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sRegisterState, sRegstateNotRegistered);
            break;
        case 4:
            error = GCFStruct_AppendIdentFV(gcf, sRegisterState, sRegstateDenied);
            break;
        default:
            error = GCFStruct_AppendIdentFV(gcf, sRegisterState, sRegstateUnknown);
            break;
        }
        if (error || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
            trace.error(sRespRegisterStateErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respGetHandsFree(int mode, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespGetHandsFree);
    GCFStruct *gcf = 0;
    gcf = getGCFfromObj(ref);
    if (gcf) {
        int error = 0;
        switch (mode) {
        case 0:
            error = GCFStruct_AppendIdentFV(gcf, sMode, sHandsfreeOn);
            break;
        case 1:
            error = GCFStruct_AppendIdentFV(gcf, sMode, sHandsfreeOff);
            break;
        }
        if (error || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
            trace.error(sRespGetHandsFreeErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

static inline int appendModemReady(GCFStruct *gcf, int ready)
{
    if (ready == 1)
        return GCFStruct_AppendIdentFV(gcf, sModemReady, sModemReadyOn);
    return GCFStruct_AppendIdentFV(gcf, sModemReady, sModemReadyOff);
}

int CtemicBthsApi::respGetPowerState(int state, int btaMode, int modemReady, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceAppendModemReady);
    GCFStruct *gcf = 0;
    gcf = getGCFfromObj(ref);
    if (gcf) {
        int known = (state <= 9) & (btaMode <= 4);
        int error = !known || GCFStruct_AppendIdentFV(gcf, sPowerState, bthsPowerStateNames[state])
                    || GCFStruct_AppendIdentFV(gcf, sBtaMode, bthsBtaModeNames[btaMode])
                    || appendModemReady(gcf, modemReady);
        if (error || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
            trace.error(sRespGetPowerStateErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respGetNetworkOperator(const char *code, const char *name, const char *shortName, int mode,
                                          int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespGetNetworkOperator);
    gcf = getGCFfromObj(ref);
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sCode, code) || GCFStruct_AppendStringFV(gcf, sName, name)
            || GCFStruct_AppendStringFV(gcf, sShortName, shortName)
            || GCFStruct_AppendIdentFV(gcf, sMode, bthsSelectNetworkNames[mode])
            || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
            trace.error(sRespGetNetworkOperatorErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::respGetLocateHandset(int reset, int result, CtemicGcfRef *ref)
{
    int ok = 1;
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespMissedCallsReset);
    gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespGetLocateHandsetDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIntFV(gcf, sReset, reset)) {
            trace.error(sRespGetLocateHandsetErrorAppendingData);
            ok = 0;
        }
        if (ref) {
            if (ok) {
                if (GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result])) {
                    trace.error(sRespGetLocateHandsetErrorAppendingData);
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

int CtemicBthsApi::respGetSourceSelection(int source, int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespGetSourceSelection);
    gcf = getGCFfromObj(ref);
    if (gcf) {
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
        if (error || GCFStruct_AppendIdentFV(gcf, sResult, bthsResultNames[result]))
            trace.error(sRespGetSourceSelectionErrorAppendingData);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}
