/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphoneapi.h"

extern "C" int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
void hbFree(void *p) __asm__("FUN_0807e3c4");
extern const CHBTraceInfo tracePhoneApi __asm__("d_09d835a8");
extern const char sGetHandsfree[] __asm__("s_099ecde0");
extern const char sPhoneEvHandsfree[] __asm__("s_099ed004");
extern const char sGetCallidPu32CallidIsNull[] __asm__("s_099ed1b0");
extern const char sCallId[] __asm__("s_099ed1e0");
extern const char sGetCallidParserError[] __asm__("s_099ed1e8");
extern const char sResult[] __asm__("s_099ed210");
extern const char sPhoneResultOk[] __asm__("s_099ed218");
extern const char sPhoneResultTimeout[] __asm__("s_099ed228");
extern const char sPhoneResultNotSupported[] __asm__("s_099ed240");
extern const char sPhoneResultNotAllowed[] __asm__("s_099ed25c");
extern const char sPhoneResultParameterError[] __asm__("s_099ed278");
extern const char sPhoneResultSystemError[] __asm__("s_099ed298");
extern const char sPhoneResultAborted[] __asm__("s_099ed2b4");
extern const char sPhoneResultNotOpen[] __asm__("s_099ed2cc");
extern const char sRespPhoneEnableParserError[] __asm__("s_099ed2e4");
extern const char sGetErrorCodeErrorCodeS[] __asm__("s_099ed314");
extern const char sPhoneSmsStorageSm[] __asm__("s_099ed344");
extern const char sPhoneSmsStorageMe[] __asm__("s_099ed35c");
extern const char sPhoneSmsStorageMt[] __asm__("s_099ed374");
extern const char sStorage[] __asm__("s_099ed3d4");
extern const char sTotal[] __asm__("s_099ed45c");
extern const char sRespSMSReadPropertyNotAbleToParseForS[] __asm__("s_099ed464");
extern const char sUsed[] __asm__("s_099ed4a4");
extern const char sLockState[] __asm__("s_099ed4f0");
extern const char sPhoneLockstateUndefined[] __asm__("s_099ed4fc");
extern const char sPhoneLockstateUnlocked[] __asm__("s_099ed518");
extern const char sPhoneLockstatePin[] __asm__("s_099ed534");
extern const char sPhoneLockstatePin2[] __asm__("s_099ed548");
extern const char sPhoneLockstatePuk[] __asm__("s_099ed560");
extern const char sPhoneLockstatePuk2[] __asm__("s_099ed574");
extern const char sPhoneLockstatePukBlocked[] __asm__("s_099ed58c");
extern const char sPhoneLockstatePuk2Blocked[] __asm__("s_099ed5a8");
extern const char sPhoneLockstateSim[] __asm__("s_099ed5c8");
extern const char sSimState[] __asm__("s_099ed5dc");
extern const char sPhoneSimstateUndefined[] __asm__("s_099ed5e8");
extern const char sPhoneSimstateNoSim[] __asm__("s_099ed604");
extern const char sPhoneSimstateInserted[] __asm__("s_099ed61c");
extern const char sPhoneSimstateReady[] __asm__("s_099ed634");
extern const char sPhoneSimstateError[] __asm__("s_099ed64c");
extern const char sNumber[] __asm__("s_099ed664");
extern const char sRssi[] __asm__("s_099ed66c");
extern const char sBer[] __asm__("d_099ed674");
extern const char sRegisterState[] __asm__("s_099ed678");
extern const char sPhoneRegstateUnknown[] __asm__("s_099ed688");
extern const char sPhoneRegstateNotRegistered[] __asm__("s_099ed6a0");
extern const char sPhoneRegstateSearching[] __asm__("s_099ed6c0");
extern const char sPhoneRegstateDenied[] __asm__("s_099ed6dc");
extern const char sPhoneRegstateRoaming[] __asm__("s_099ed6f4");
extern const char sPhoneRegstateHome[] __asm__("s_099ed70c");
extern const char sPhoneRegstateOperatorDenied[] __asm__("s_099ed720");
extern const char sMode[] __asm__("s_099eda3c");
extern const char sPhoneHandsfreeOn[] __asm__("s_099eda44");
extern const char sPowerState[] __asm__("s_099edaac");
extern const char sPhonePowerstateUndefined[] __asm__("s_099edab8");
extern const char sPhonePowerstateOff[] __asm__("s_099edad4");
extern const char sPhonePowerstateOn[] __asm__("s_099edaec");
extern const char sPhonePowerstateSwitchingOff[] __asm__("s_099edb00");
extern const char sPhonePowerstateSwitchingOn[] __asm__("s_099edb20");
extern const char sPhonePowerstateError[] __asm__("s_099edb40");
extern const char sCradleState[] __asm__("s_099edb58");
extern const char sPhoneCradlestateUndefined[] __asm__("s_099edb68");
extern const char sPhoneCradlestateNotConnected[] __asm__("s_099edb84");
extern const char sPhoneCradlestateConnected[] __asm__("s_099edba4");
extern const char sPhoneCradlestateAttached[] __asm__("s_099edbc0");
extern const char sName[] __asm__("s_099edce0");
extern const char sIndex[] __asm__("s_099ee254");
extern const char sServiceCenter[] __asm__("s_099ee430");
extern const char sRespSMSShowDetailsNotAbleToParseMessageS[] __asm__("s_099ee440");
extern const char sText[] __asm__("s_099ee484");
extern const char sYear[] __asm__("s_099ee48c");
extern const char sRespSMSShowDetailsParserErrorS[] __asm__("s_099ee494");
extern const char sMonth[] __asm__("s_099ee4cc");
extern const char sDay[] __asm__("d_099ee4d4");
extern const char sHour[] __asm__("s_099ee4d8");
extern const char sMinute[] __asm__("s_099ee4e0");
extern const char sSecond[] __asm__("s_099ee4e8");
extern const char sTimezone[] __asm__("s_099ee4f0");
extern const char sStatus[] __asm__("s_099ee4fc");
extern const char sPhoneSmsstatusReceivedUnread[] __asm__("s_099ee504");
extern const char sPhoneSmsstatusReceivedRead[] __asm__("s_099ee524");
extern const char sPhoneSmsstatusStoredUnsent[] __asm__("s_099ee544");
extern const char sPhoneSmsstatusStoredSent[] __asm__("s_099ee564");
extern const char sRespSMSShowDetailsGcfparIsNull[] __asm__("s_099ee580");
extern const char sRespSMSReadDetailsNotAbleToParseMessageS[] __asm__("s_099ee6a8");
extern const char sRespSMSReadDetailsParserErrorS[] __asm__("s_099ee6ec");
extern const char sRespSMSReadDetailsGcfparIsNull[] __asm__("s_099ee724");
extern const char sSimId[] __asm__("s_099ee75c");
extern const char sRespSerialNumberSIMIDNotAbleToParseMessageS[] __asm__("s_099ee764");
extern const char sRespSerialNumberSIMIDGcfparIsNull[] __asm__("s_099ee7ac");
extern const char sImei[] __asm__("s_099ee7e4");
extern const char sRespSerialNumberIMEINotAbleToParseMessageS[] __asm__("s_099ee7ec");
extern const char sRespSerialNumberIMEIGcfparIsNull[] __asm__("s_099ee834");
extern const char sImsi[] __asm__("s_099ee86c");
extern const char sRespSerialNumberIMSINotAbleToParseMessageS[] __asm__("s_099ee874");
extern const char sRespSerialNumberIMSIGcfparIsNull[] __asm__("s_099ee8bc");
extern const char sPhoneInbandRingingUndefined[] __asm__("s_099ee8f4");
extern const char sPhoneInbandRingingSupported[] __asm__("s_099ee914");
extern const char sPhoneInbandRingingNotSupported[] __asm__("s_099ee934");
extern const char sPhoneEchoCancellationOff[] __asm__("s_099ee958");
extern const char sPhoneEchoCancellationOn[] __asm__("s_099ee974");
extern const char sPhoneClirmodeDependant[] __asm__("s_099ee9dc");
extern const char sPhoneClirmodeInvoke[] __asm__("s_099ee9f8");
extern const char sPhoneClirmodeSuppress[] __asm__("s_099eea10");
extern const char sPhoneCallclassVoice[] __asm__("s_099eea30");
extern const char sPhoneCallclassData[] __asm__("s_099eea48");
extern const char sPhoneCallclassFax[] __asm__("s_099eea60");
extern const char sClass[] __asm__("s_099eea74");
extern const char sEventSMSReceivedStorageNotKnownS[] __asm__("s_099eea98");
extern const char sEventSMSReceivedNotAbleToParseForS[] __asm__("s_099eead4");
extern const char sEventSMSReceivedGcfparIsNull[] __asm__("s_099eeb14");
extern const char sPhoneSsstatusInactive[] __asm__("s_099eeb48");
extern const char sPhoneSsstatusActive[] __asm__("s_099eeb60");
extern const char sPhoneSsstatusUnknown[] __asm__("s_099eeb78");
extern const char sPhoneSsstatusTempRestricted[] __asm__("s_099eeb90");
extern const char sPhoneSsstatusTempAllowed[] __asm__("s_099eebb0");
extern const char sEventCLIRStatusNotKnownS[] __asm__("s_099eebcc");
extern const char sEventCLIRNotAbleToParseForS[] __asm__("s_099eec00");
extern const char sEventCLIRModeNotKnownS[] __asm__("s_099eec38");
extern const char sEventCLIRGcfparIsNull[] __asm__("s_099eec68");
extern const char sEventCallWaitingStatusNotKnownS[] __asm__("s_099eec94");
extern const char sEventCallWaitingNotAbleToParseForS[] __asm__("s_099eeccc");
extern const char sEventCallWaitingClassNotKnownS[] __asm__("s_099eed0c");
extern const char sEventCallWaitingGcfparIsNull[] __asm__("s_099eed44");

void Ctemicphoneapi::respLockState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int state = 0;
    int rc = 1;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sLockState, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneLockstateUndefined, value) == 0)
                state = 11;
            else if (StarRec_PAL_strcmp(sPhoneLockstateUnlocked, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhoneLockstatePin, value) == 0)
                state = 1;
            else if (StarRec_PAL_strcmp(sPhoneLockstatePin2, value) == 0)
                state = 2;
            else if (StarRec_PAL_strcmp(sPhoneLockstatePuk, value) == 0)
                state = 3;
            else if (StarRec_PAL_strcmp(sPhoneLockstatePuk2, value) == 0)
                state = 4;
            else if (StarRec_PAL_strcmp(sPhoneLockstatePukBlocked, value) == 0)
                state = 5;
            else if (StarRec_PAL_strcmp(sPhoneLockstatePuk2Blocked, value) == 0)
                state = 6;
            else if (StarRec_PAL_strcmp(sPhoneLockstateSim, value) == 0)
                state = 8;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respLockState(state, rc, cookie);
}

void Ctemicphoneapi::respSimState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int rc = 1;
    int state = 0;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sSimState, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneSimstateUndefined, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhoneSimstateNoSim, value) == 0)
                state = 1;
            else if (StarRec_PAL_strcmp(sPhoneSimstateInserted, value) == 0)
                state = 2;
            else if (StarRec_PAL_strcmp(sPhoneSimstateReady, value) == 0)
                state = 3;
            else if (StarRec_PAL_strcmp(sPhoneSimstateError, value) == 0)
                state = 4;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respSimState(state, rc, cookie);
}

void Ctemicphoneapi::respRegisterState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int state = 0;
    int rc = 1;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sRegisterState, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneRegstateUnknown, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhoneRegstateNotRegistered, value) == 0)
                state = 1;
            else if (StarRec_PAL_strcmp(sPhoneRegstateSearching, value) == 0)
                state = 3;
            else if (StarRec_PAL_strcmp(sPhoneRegstateDenied, value) == 0)
                state = 4;
            else if (StarRec_PAL_strcmp(sPhoneRegstateRoaming, value) == 0)
                state = 5;
            else if (StarRec_PAL_strcmp(sPhoneRegstateHome, value) == 0)
                state = 2;
            else if (StarRec_PAL_strcmp(sPhoneRegstateOperatorDenied, value) == 0)
                state = 1;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respRegisterState(state, rc, cookie);
}

void Ctemicphoneapi::respPowerState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int state = 0;
    int rc = 1;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sPowerState, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhonePowerstateUndefined, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhonePowerstateOff, value) == 0)
                state = 1;
            else if (StarRec_PAL_strcmp(sPhonePowerstateOn, value) == 0)
                state = 2;
            else if (StarRec_PAL_strcmp(sPhonePowerstateSwitchingOff, value) == 0)
                state = 3;
            else if (StarRec_PAL_strcmp(sPhonePowerstateSwitchingOn, value) == 0)
                state = 4;
            else if (StarRec_PAL_strcmp(sPhonePowerstateError, value) == 0)
                state = 5;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respPowerState(state, rc, cookie);
}

void Ctemicphoneapi::respCradleState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int rc = 1;
    int state = 0;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sCradleState, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneCradlestateUndefined, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhoneCradlestateNotConnected, value) == 0)
                state = 1;
            else if (StarRec_PAL_strcmp(sPhoneCradlestateConnected, value) == 0)
                state = 2;
            else if (StarRec_PAL_strcmp(sPhoneCradlestateAttached, value) == 0)
                state = 3;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respCradleState(state, rc, cookie);
}

void Ctemicphoneapi::respInbandRinging(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int rc = 1;
    int state = 0;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sMode, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneInbandRingingUndefined, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhoneInbandRingingSupported, value) == 0)
                state = 1;
            else if (StarRec_PAL_strcmp(sPhoneInbandRingingNotSupported, value) == 0)
                state = 2;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respInbandRinging(state, rc, cookie);
}

void Ctemicphoneapi::respEchoCancellation(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int rc = 1;
    int state = 0;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetIdentifier(gcf, sMode, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneEchoCancellationOff, value) == 0)
                state = 0;
            else if (StarRec_PAL_strcmp(sPhoneEchoCancellationOn, value) == 0)
                state = 1;
            else
                rc = 5;
        } else {
            rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respEchoCancellation(state, rc, cookie);
}

void Ctemicphoneapi::respSignalQuality(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    int rc = 1;
    register int zero __asm__("r0") = 0;
    int *rssi = (int *)zero;
    int *ber = (int *)zero;
    int rssiValue = 0;
    int berValue = 0;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetInteger(gcf, sRssi, &rssi) == 0) {
            if (rssi)
                rssiValue = *rssi;
        } else {
            rc = 5;
        }
        if (GCFStruct_GetInteger(gcf, sBer, &ber) == 0) {
            if (ber)
                berValue = *ber;
        } else {
            rc = 5;
        }
    }
    if (listener)
        listener->respSignalQuality(rssiValue, berValue, rc, cookie);
}

void Ctemicphoneapi::respCallList(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    int rc = 1;
    CtemicphoneCall *calls = 0;
    int count = 0;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        int usable = rc == 1 || rc == 7;
        if (usable) {
            calls = getCallList(gcf, &count);
            if (!calls)
                rc = 5;
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respCallList(rc, cookie, calls, count);
    if (calls)
        hbFree(calls);
}

void Ctemicphoneapi::respSMSReadProperty(CtemicphoneapiListener *listener, GCFStruct *gcf,
                                         CtemicscpCallback *cookie)
{
    CHBTrace trace(&tracePhoneApi);
    int rc = getErrorCode(gcf);
    int *total = 0;
    int *used = 0;
    int totalValue = 0;
    int usedValue = 0;
    if (!gcf)
        return;
    if (GCFStruct_GetInteger(gcf, sTotal, &total) == 0) {
        totalValue = *total;
    } else {
        trace.error(sRespSMSReadPropertyNotAbleToParseForS, sTotal);
        rc = 5;
    }
    if (GCFStruct_GetInteger(gcf, sUsed, &used) == 0) {
        usedValue = *used;
    } else {
        trace.error(sRespSMSReadPropertyNotAbleToParseForS, sUsed);
        rc = 5;
    }
    if (listener)
        listener->respSMSReadProperty(totalValue, usedValue, rc, cookie);
}

void Ctemicphoneapi::respDial(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    int rc = getErrorCode(gcf);
    int callId = 0xffff;
    CHBTrace trace(&tracePhoneApi);
    m_redialId = 0;
    if (!getCallid(&callId, gcf))
        rc = 5;
    if (listener)
        listener->respDial(callId, rc, cookie);
}

void Ctemicphoneapi::respHandsfree(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    int rc = 1;
    register int zero __asm__("r0") = 0;
    char *mode = (char *)zero;
    CHBTrace trace(&tracePhoneApi);
    if (gcf && m_connection) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        int handsfree = (gcf->type == 2 &&
                         StarRec_PAL_strcmp(gcf->dest->name,
                                            (CHBString(*m_connection) += sGetHandsfree).c_str()) == 0) ||
                        (gcf->type == 4 && StarRec_PAL_strcmp(sPhoneEvHandsfree, gcf->name) == 0);
        if (handsfree) {
            if (GCFStruct_GetIdentifier(gcf, sMode, &mode) == 0) {
                if (StarRec_PAL_strcmp(sPhoneHandsfreeOn, mode) == 0)
                    m_muted = 0;
                else
                    m_muted = 1;
            } else {
                rc = 5;
            }
        }
    } else {
        rc = 5;
    }
    if (listener)
        listener->respHandsfree(m_muted, rc, cookie);
}

void Ctemicphoneapi::respReadSIMID(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    CHBTrace trace(&tracePhoneApi);
    int rc = 1;
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetString(gcf, sSimId, &value)) {
            trace.error(sRespSerialNumberSIMIDNotAbleToParseMessageS, sSimId);
            rc = 5;
        }
    } else {
        trace.error(sRespSerialNumberSIMIDGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respReadSIMID(value, rc, cookie);
}

void Ctemicphoneapi::respReadIMEI(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    CHBTrace trace(&tracePhoneApi);
    int rc = 1;
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetString(gcf, sImei, &value)) {
            trace.error(sRespSerialNumberIMEINotAbleToParseMessageS, sImei);
            rc = 5;
        }
    } else {
        trace.error(sRespSerialNumberIMEIGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respReadIMEI(value, rc, cookie);
}

void Ctemicphoneapi::respReadIMSI(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    CHBTrace trace(&tracePhoneApi);
    int rc = 1;
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    if (gcf) {
        if (gcf->type != 4)
            rc = getErrorCode(gcf);
        if (GCFStruct_GetString(gcf, sImsi, &value)) {
            trace.error(sRespSerialNumberIMSINotAbleToParseMessageS, sImsi);
            rc = 5;
        }
    } else {
        trace.error(sRespSerialNumberIMSIGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respReadIMSI(value, rc, cookie);
}

void Ctemicphoneapi::eventSMSReceived(CtemicphoneapiListener *listener, GCFStruct *gcf)
{
    int rc = 1;
    int storage = 3;
    int index = -1;
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    int *indexValue = (int *)zero;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (GCFStruct_GetIdentifier(gcf, sStorage, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneSmsStorageMt, value) == 0) {
                storage = 2;
            } else if (StarRec_PAL_strcmp(sPhoneSmsStorageMe, value) == 0) {
                storage = 1;
            } else if (StarRec_PAL_strcmp(sPhoneSmsStorageSm, value) == 0) {
                storage = 0;
            } else {
                trace.error(sEventSMSReceivedStorageNotKnownS, value);
                rc = 5;
            }
        } else {
            trace.error(sEventSMSReceivedNotAbleToParseForS, sStorage);
            rc = 5;
        }
        if (GCFStruct_GetInteger(gcf, sIndex, &indexValue)) {
            trace.error(sEventSMSReceivedNotAbleToParseForS, sIndex);
            rc = 5;
        } else {
            index = *indexValue;
        }
    } else {
        trace.error(sEventSMSReceivedGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respSMSReceived(index, storage, rc, 0);
}

void Ctemicphoneapi::eventCLIR(CtemicphoneapiListener *listener, GCFStruct *gcf)
{
    int rc = 1;
    int status = 2;
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    char *modeValue = (char *)zero;
    int mode = zero;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (GCFStruct_GetIdentifier(gcf, sStatus, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneSsstatusInactive, value) == 0) {
                status = 0;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusActive, value) == 0) {
                status = 1;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusUnknown, value) == 0) {
                status = 2;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusTempRestricted, value) == 0) {
                status = 3;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusTempAllowed, value) == 0) {
                status = 4;
            } else {
                trace.error(sEventCLIRStatusNotKnownS, value);
                rc = 5;
            }
        } else {
            trace.error(sEventCLIRNotAbleToParseForS, sStatus);
            rc = 5;
        }
        if (GCFStruct_GetIdentifier(gcf, sMode, &modeValue)) {
            trace.error(sEventCLIRNotAbleToParseForS, sMode);
            rc = 5;
        } else {
            if (StarRec_PAL_strcmp(sPhoneClirmodeDependant, modeValue) == 0) {
                mode = 0;
            } else if (StarRec_PAL_strcmp(sPhoneClirmodeInvoke, modeValue) == 0) {
                mode = 1;
            } else if (StarRec_PAL_strcmp(sPhoneClirmodeSuppress, modeValue) == 0) {
                mode = 2;
            } else {
                trace.error(sEventCLIRModeNotKnownS, modeValue);
                rc = 5;
            }
        }
    } else {
        trace.error(sEventCLIRGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respCLIRStatus(status, mode, rc, 0);
}

void Ctemicphoneapi::eventCallWaiting(CtemicphoneapiListener *listener, GCFStruct *gcf)
{
    int rc = 1;
    int status = 2;
    register int zero __asm__("r0") = 0;
    char *value = (char *)zero;
    char *classValue = (char *)zero;
    int serviceClass = zero;
    CHBTrace trace(&tracePhoneApi);
    if (gcf) {
        if (GCFStruct_GetIdentifier(gcf, sStatus, &value) == 0) {
            if (StarRec_PAL_strcmp(sPhoneSsstatusInactive, value) == 0) {
                status = 0;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusActive, value) == 0) {
                status = 1;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusUnknown, value) == 0) {
                status = 2;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusTempRestricted, value) == 0) {
                status = 3;
            } else if (StarRec_PAL_strcmp(sPhoneSsstatusTempAllowed, value) == 0) {
                status = 4;
            } else {
                trace.error(sEventCallWaitingStatusNotKnownS, value);
                rc = 5;
            }
        } else {
            trace.error(sEventCallWaitingNotAbleToParseForS, sStatus);
            rc = 5;
        }
        if (GCFStruct_GetIdentifier(gcf, sClass, &classValue)) {
            trace.error(sEventCallWaitingNotAbleToParseForS, sMode);
            rc = 5;
        } else {
            if (StarRec_PAL_strcmp(sPhoneCallclassVoice, classValue) == 0) {
                serviceClass = 0;
            } else if (StarRec_PAL_strcmp(sPhoneCallclassData, classValue) == 0) {
                serviceClass = 1;
            } else if (StarRec_PAL_strcmp(sPhoneCallclassFax, classValue) == 0) {
                serviceClass = 2;
            } else {
                trace.error(sEventCallWaitingClassNotKnownS, classValue);
                rc = 5;
            }
        }
    } else {
        trace.error(sEventCallWaitingGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respCallWaitingStatus(status, serviceClass, rc, 0);
}

void Ctemicphoneapi::respSMSPeekDetail(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    int rc = getErrorCode(gcf);
    CHBTrace trace(&tracePhoneApi);
    register int zero __asm__("r0") = 0;
    char *serviceCenter;
    char *name;
    char *number;
    char *text;
    int *year;
    int *month;
    int *day;
    int *hour;
    int *minute;
    int *second;
    int *timezone;
    char *value;
    int yearValue;
    int monthValue;
    int dayValue;
    int hourValue;
    int minuteValue;
    int secondValue;
    int timezoneValue;
    text = (char *)zero;
    serviceCenter = (char *)zero;
    name = (char *)zero;
    number = (char *)zero;
    value = (char *)zero;
    year = (int *)zero;
    month = (int *)zero;
    day = (int *)zero;
    hour = (int *)zero;
    minute = (int *)zero;
    second = (int *)zero;
    timezone = (int *)zero;
    yearValue = zero;
    monthValue = zero;
    dayValue = zero;
    hourValue = zero;
    minuteValue = zero;
    secondValue = zero;
    timezoneValue = zero;
    int status = 4;
    if (gcf) {
        if (GCFStruct_GetString(gcf, sServiceCenter, &serviceCenter)) {
            trace.error(sRespSMSShowDetailsNotAbleToParseMessageS, sServiceCenter);
            rc = 5;
        }
        if (GCFStruct_GetString(gcf, sName, &name)) {
            trace.error(sRespSMSShowDetailsNotAbleToParseMessageS, sName);
            rc = 5;
        }
        if (GCFStruct_GetString(gcf, sNumber, &number)) {
            trace.error(sRespSMSShowDetailsNotAbleToParseMessageS, sNumber);
            rc = 5;
        }
        if (GCFStruct_GetString(gcf, sText, &text)) {
            trace.error(sRespSMSShowDetailsNotAbleToParseMessageS, sText);
            rc = 5;
        }
        if (GCFStruct_GetInteger(gcf, sYear, &year)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sYear);
            rc = 5;
        } else {
            yearValue = *year;
        }
        if (GCFStruct_GetInteger(gcf, sMonth, &month)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sMonth);
            rc = 5;
        } else {
            monthValue = *month;
        }
        if (GCFStruct_GetInteger(gcf, sDay, &day)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sDay);
            rc = 5;
        } else {
            dayValue = *day;
        }
        if (GCFStruct_GetInteger(gcf, sHour, &hour)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sHour);
            rc = 5;
        } else {
            hourValue = *hour;
        }
        if (GCFStruct_GetInteger(gcf, sMinute, &minute)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sMinute);
            rc = 5;
        } else {
            minuteValue = *minute;
        }
        if (GCFStruct_GetInteger(gcf, sSecond, &second)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sSecond);
            rc = 5;
        } else {
            secondValue = *second;
        }
        if (GCFStruct_GetInteger(gcf, sTimezone, &timezone)) {
            trace.error(sRespSMSShowDetailsParserErrorS, sTimezone);
            rc = 5;
        } else {
            timezoneValue = *timezone;
        }
        if (GCFStruct_GetIdentifier(gcf, sStatus, &value) == 0) {
            status = 0;
            if (StarRec_PAL_strcmp(sPhoneSmsstatusReceivedUnread, value)) {
                status = 1;
                if (StarRec_PAL_strcmp(sPhoneSmsstatusReceivedRead, value)) {
                    status = 2;
                    if (StarRec_PAL_strcmp(sPhoneSmsstatusStoredUnsent, value)) {
                        status = 3;
                        if (StarRec_PAL_strcmp(sPhoneSmsstatusStoredSent, value)) {
                            trace.error(sRespSMSShowDetailsParserErrorS, sStatus);
                            rc = 5;
                            status = 4;
                        }
                    }
                }
            }
        } else {
            trace.error(sRespSMSShowDetailsParserErrorS, sStatus);
            rc = 5;
        }
    } else {
        trace.error(sRespSMSShowDetailsGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respSMSPeekDetail(text, serviceCenter, name, number, yearValue, monthValue, dayValue, hourValue,
                                    minuteValue, secondValue, timezoneValue, status, rc, cookie);
}

void Ctemicphoneapi::respSMSReadDetail(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
{
    int rc = getErrorCode(gcf);
    CHBTrace trace(&tracePhoneApi);
    register int zero __asm__("r0") = 0;
    char *serviceCenter;
    char *name;
    char *number;
    char *text;
    int *year;
    int *month;
    int *day;
    int *hour;
    int *minute;
    int *second;
    int *timezone;
    char *value;
    int yearValue;
    int monthValue;
    int dayValue;
    int hourValue;
    int minuteValue;
    int secondValue;
    int timezoneValue;
    text = (char *)zero;
    serviceCenter = (char *)zero;
    name = (char *)zero;
    number = (char *)zero;
    value = (char *)zero;
    year = (int *)zero;
    month = (int *)zero;
    day = (int *)zero;
    hour = (int *)zero;
    minute = (int *)zero;
    second = (int *)zero;
    timezone = (int *)zero;
    yearValue = zero;
    monthValue = zero;
    dayValue = zero;
    hourValue = zero;
    minuteValue = zero;
    secondValue = zero;
    timezoneValue = zero;
    int status = 4;
    if (gcf) {
        if (GCFStruct_GetString(gcf, sServiceCenter, &serviceCenter)) {
            trace.error(sRespSMSReadDetailsNotAbleToParseMessageS, sServiceCenter);
            rc = 5;
        }
        if (GCFStruct_GetString(gcf, sName, &name)) {
            trace.error(sRespSMSReadDetailsNotAbleToParseMessageS, sName);
            rc = 5;
        }
        if (GCFStruct_GetString(gcf, sNumber, &number)) {
            trace.error(sRespSMSReadDetailsNotAbleToParseMessageS, sNumber);
            rc = 5;
        }
        if (GCFStruct_GetString(gcf, sText, &text)) {
            trace.error(sRespSMSReadDetailsNotAbleToParseMessageS, sText);
            rc = 5;
        }
        if (GCFStruct_GetInteger(gcf, sYear, &year)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sYear);
            rc = 5;
        } else {
            yearValue = *year;
        }
        if (GCFStruct_GetInteger(gcf, sMonth, &month)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sMonth);
            rc = 5;
        } else {
            monthValue = *month;
        }
        if (GCFStruct_GetInteger(gcf, sDay, &day)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sDay);
            rc = 5;
        } else {
            dayValue = *day;
        }
        if (GCFStruct_GetInteger(gcf, sHour, &hour)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sHour);
            rc = 5;
        } else {
            hourValue = *hour;
        }
        if (GCFStruct_GetInteger(gcf, sMinute, &minute)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sMinute);
            rc = 5;
        } else {
            minuteValue = *minute;
        }
        if (GCFStruct_GetInteger(gcf, sSecond, &second)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sSecond);
            rc = 5;
        } else {
            secondValue = *second;
        }
        if (GCFStruct_GetInteger(gcf, sTimezone, &timezone)) {
            trace.error(sRespSMSReadDetailsParserErrorS, sTimezone);
            rc = 5;
        } else {
            timezoneValue = *timezone;
        }
        if (GCFStruct_GetIdentifier(gcf, sStatus, &value) == 0) {
            status = 0;
            if (StarRec_PAL_strcmp(sPhoneSmsstatusReceivedUnread, value)) {
                status = 1;
                if (StarRec_PAL_strcmp(sPhoneSmsstatusReceivedRead, value)) {
                    status = 2;
                    if (StarRec_PAL_strcmp(sPhoneSmsstatusStoredUnsent, value)) {
                        status = 3;
                        if (StarRec_PAL_strcmp(sPhoneSmsstatusStoredSent, value)) {
                            trace.error(sRespSMSReadDetailsParserErrorS, sStatus);
                            rc = 5;
                            status = 4;
                        }
                    }
                }
            }
        } else {
            trace.error(sRespSMSReadDetailsParserErrorS, sStatus);
            rc = 5;
        }
    } else {
        trace.error(sRespSMSReadDetailsGcfparIsNull);
        rc = 5;
    }
    if (listener)
        listener->respSMSReadDetail(text, serviceCenter, name, number, yearValue, monthValue, dayValue, hourValue,
                                    minuteValue, secondValue, timezoneValue, status, rc, cookie);
}

int Ctemicphoneapi::getErrorCode(GCFStruct *gcf)
{
    int rc = 1;
    char *result = 0;
    CHBTrace trace(&tracePhoneApi);
    if (!gcf) {
        rc = 5;
    } else if (GCFStruct_GetIdentifier(gcf, sResult, &result) == 0) {
        if (StarRec_PAL_strcmp(sPhoneResultOk, result) == 0)
            rc = 1;
        else if (StarRec_PAL_strcmp(sPhoneResultTimeout, result) == 0)
            rc = 0;
        else if (StarRec_PAL_strcmp(sPhoneResultNotSupported, result) == 0)
            rc = 2;
        else if (StarRec_PAL_strcmp(sPhoneResultNotAllowed, result) == 0)
            rc = 3;
        else if (StarRec_PAL_strcmp(sPhoneResultParameterError, result) == 0)
            rc = 4;
        else if (StarRec_PAL_strcmp(sPhoneResultSystemError, result) == 0)
            rc = 5;
        else if (StarRec_PAL_strcmp(sPhoneResultAborted, result) == 0)
            rc = 6;
        else if (StarRec_PAL_strcmp(sPhoneResultNotOpen, result) == 0)
            rc = 7;
    } else {
        trace.warning(sRespPhoneEnableParserError);
        rc = 5;
    }
    if (rc != 1 && result)
        trace.info(sGetErrorCodeErrorCodeS, result);
    return rc;
}

int Ctemicphoneapi::getCallid(int *callId, GCFStruct *gcf)
{
    int ok = 1;
    register int zero __asm__("r0") = 0;
    int *value = (int *)zero;
    CHBTrace trace(&tracePhoneApi);
    if (!callId) {
        trace.error(sGetCallidPu32CallidIsNull);
        ok = 0;
    } else if (!gcf) {
        *callId = 0xffff;
        ok = 0;
    } else if (GCFStruct_GetInteger(gcf, sCallId, &value)) {
        trace.error(sGetCallidParserError);
        *callId = 0xffff;
        ok = 0;
    } else {
        *callId = *value;
    }
    return ok;
}
