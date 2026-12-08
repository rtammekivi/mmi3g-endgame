/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDevMessageC1EP17CSGTelDevPhoneApi13CBSSMessageId=0x084b0b0c */
#include "CHBTrace.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceGetHandsfree __asm__("d_09cddde8");
extern const char msgGetHandsfree[] __asm__("s_09533680");
extern const CBSSMessageId idGetHandsfree __asm__("d_095336a8");
extern const char nameGetHandsfree[] __asm__("s_095336b0");
extern const CHBTraceInfo traceMPY_CallTransfer __asm__("d_09cdde00");
extern const char msgMPY_CallTransfer[] __asm__("s_095336c0");
extern const CBSSMessageId idMPY_CallTransfer __asm__("d_095336ec");
extern const char nameMPY_CallTransfer[] __asm__("s_095336f4");
extern const CHBTraceInfo traceMPY_Replace __asm__("d_09cdde30");
extern const char msgMPY_Replace[] __asm__("s_09533744");
extern const CBSSMessageId idMPY_Replace __asm__("d_0953376c");
extern const char nameMPY_Replace[] __asm__("s_09533774");
extern const CHBTraceInfo traceMPY_Reject __asm__("d_09cdde48");
extern const char msgMPY_Reject[] __asm__("s_09533784");
extern const CBSSMessageId idMPY_Reject __asm__("d_095337ac");
extern const char nameMPY_Reject[] __asm__("s_095337b4");
extern const CHBTraceInfo traceMPY_Conference __asm__("d_09cdde60");
extern const char msgMPY_Conference[] __asm__("s_095337c0");
extern const CBSSMessageId idMPY_Conference __asm__("d_095337ec");
extern const char nameMPY_Conference[] __asm__("s_095337f4");
extern const CHBTraceInfo traceMPY_Swap __asm__("d_09cdde78");
extern const char msgMPY_Swap[] __asm__("s_09533804");
extern const CBSSMessageId idMPY_Swap __asm__("d_09533828");
extern const char nameMPY_Swap[] __asm__("s_09533830");
extern const CHBTraceInfo traceRH_Reject __asm__("d_09cdde90");
extern const char msgRH_Reject[] __asm__("s_0953383c");
extern const CBSSMessageId idRH_Reject __asm__("d_09533860");
extern const char nameRH_Reject[] __asm__("s_09533868");
extern const CHBTraceInfo traceRH_Accept __asm__("d_09cddea8");
extern const char msgRH_Accept[] __asm__("s_09533874");
extern const CBSSMessageId idRH_Accept __asm__("d_09533898");
extern const char nameRH_Accept[] __asm__("s_095338a0");
extern const CHBTraceInfo traceRH_Hold __asm__("d_09cddec0");
extern const char msgRH_Hold[] __asm__("s_095338ac");
extern const CBSSMessageId idRH_Hold __asm__("d_095338d0");
extern const char nameRH_Hold[] __asm__("s_095338d8");
extern const CHBTraceInfo traceResume __asm__("d_09cdded8");
extern const char msgResume[] __asm__("s_095338e4");
extern const CBSSMessageId idResume __asm__("d_09533908");
extern const char nameResume[] __asm__("s_09533910");
extern const CHBTraceInfo traceHold __asm__("d_09cddef0");
extern const char msgHold[] __asm__("s_09533918");
extern const CBSSMessageId idHold __asm__("d_09533938");
extern const char nameHold[] __asm__("s_09533940");
extern const CHBTraceInfo traceAccept __asm__("d_09cddf20");
extern const char msgAccept[] __asm__("s_0953398c");
extern const CBSSMessageId idAccept __asm__("d_095339b0");
extern const char nameAccept[] __asm__("s_095339b8");
extern const CHBTraceInfo traceGetRegisterState __asm__("d_09cddf38");
extern const char msgGetRegisterState[] __asm__("s_095339c0");
extern const CBSSMessageId idGetRegisterState __asm__("d_095339ec");
extern const char nameGetRegisterState[] __asm__("s_095339f4");
extern const CHBTraceInfo traceHangupAll __asm__("d_09cddf50");
extern const char msgHangupAll[] __asm__("s_09533a08");
extern const CBSSMessageId idHangupAll __asm__("d_09533a2c");
extern const char nameHangupAll[] __asm__("s_09533a34");
extern const CHBTraceInfo traceReadProductionData __asm__("d_09cddf98");
extern const char msgReadProductionData[] __asm__("s_09533aa4");
extern const CBSSMessageId idReadProductionData __asm__("d_09533ad4");
extern const char nameReadProductionData[] __asm__("s_09533adc");
extern const CHBTraceInfo traceGetMuteState __asm__("d_09cddff8");
extern const char msgGetMuteState[] __asm__("s_09533b40");
extern const CBSSMessageId idGetMuteState __asm__("d_09533b68");
extern const char nameGetMuteState[] __asm__("s_09533b70");
extern const CHBTraceInfo traceGetMobileStandard __asm__("d_09cde010");
extern const char msgGetMobileStandard[] __asm__("s_09533b80");
extern const CBSSMessageId idGetMobileStandard __asm__("d_09533bac");
extern const char nameGetMobileStandard[] __asm__("s_09533bb4");
extern const CHBTraceInfo traceReadIMEI __asm__("d_09cde040");
extern const char msgReadIMEI[] __asm__("s_09533bc8");
extern const CBSSMessageId idReadIMEI __asm__("d_09533bec");
extern const char nameReadIMEI[] __asm__("s_09533bf4");
extern const CHBTraceInfo traceGetSupportedFeatures __asm__("d_09cde0b8");
extern const char msgGetSupportedFeatures[] __asm__("s_09533c00");
extern const CBSSMessageId idGetSupportedFeatures __asm__("d_09533c30");
extern const char nameGetSupportedFeatures[] __asm__("s_09533c38");
extern const CHBTraceInfo traceGetCallList __asm__("d_09cde0e8");
extern const char msgGetCallList[] __asm__("s_09533ca8");
extern const CBSSMessageId idGetCallList __asm__("d_09533cd0");
extern const char nameGetCallList[] __asm__("s_09533cd8");
extern const CHBTraceInfo traceReadRingtoneProperties __asm__("d_09cde130");
extern const char msgReadRingtoneProperties[] __asm__("s_09533d94");
extern const CBSSMessageId idReadRingtoneProperties __asm__("d_09533dc8");
extern const char nameReadRingtoneProperties[] __asm__("s_09533dd0");
extern const CHBTraceInfo traceGetDriverInfo __asm__("d_09cde148");
extern const char msgGetDriverInfo[] __asm__("s_09533de8");
extern const CBSSMessageId idGetDriverInfo __asm__("d_09533e10");
extern const char nameGetDriverInfo[] __asm__("s_09533e18");
extern const CHBTraceInfo traceRestoreFactorySettings __asm__("d_09cde160");
extern const char msgRestoreFactorySettings[] __asm__("s_09533e28");
extern const CBSSMessageId idRestoreFactorySettings __asm__("d_09533e5c");
extern const char nameRestoreFactorySettings[] __asm__("s_09533e64");
extern const CHBTraceInfo traceGetTemperature __asm__("d_09cde1a8");
extern const char msgGetTemperature[] __asm__("s_09533ec4");
extern const CBSSMessageId idGetTemperature __asm__("d_09533ef0");
extern const char nameGetTemperature[] __asm__("s_09533ef8");
extern const CHBTraceInfo traceGetNetworkOperator __asm__("d_09cde1c0");
extern const char msgGetNetworkOperator[] __asm__("s_09533f08");
extern const CBSSMessageId idGetNetworkOperator __asm__("d_09533f38");
extern const char nameGetNetworkOperator[] __asm__("s_09533f40");
extern const CHBTraceInfo traceGetHFPVersion __asm__("d_09cde1d8");
extern const char msgGetHFPVersion[] __asm__("s_09533f54");
extern const CBSSMessageId idGetHFPVersion __asm__("d_09533f7c");
extern const char nameGetHFPVersion[] __asm__("s_09533f84");
extern const CHBTraceInfo traceDiagAntenna __asm__("d_09cde1f0");
extern const char msgDiagAntenna[] __asm__("s_09533f94");
extern const CBSSMessageId idDiagAntenna __asm__("d_09533fbc");
extern const char nameDiagAntenna[] __asm__("s_09533fc4");
extern const CHBTraceInfo traceGetPINCount __asm__("d_09cde208");
extern const char msgGetPINCount[] __asm__("s_09533fd4");
extern const CBSSMessageId idGetPINCount __asm__("d_09533ffc");
extern const char nameGetPINCount[] __asm__("s_09534004");
extern const CHBTraceInfo traceGetLocalSIMState __asm__("d_09cde220");
extern const char msgGetLocalSIMState[] __asm__("s_09534014");
extern const CBSSMessageId idGetLocalSIMState __asm__("d_09534040");
extern const char nameGetLocalSIMState[] __asm__("s_09534048");
extern const CHBTraceInfo traceGetTempState __asm__("d_09cde238");
extern const char msgGetTempState[] __asm__("s_0953405c");
extern const CBSSMessageId idGetTempState __asm__("d_09534084");
extern const char nameGetTempState[] __asm__("s_0953408c");

int CSGTelDevPhoneApi::Call_GetHandsfree(int a)
{
    CHBTrace trace(&traceGetHandsfree);
    trace.info(msgGetHandsfree);
    CTelDevMessage msg(this, idGetHandsfree);
    return send(lookup(nameGetHandsfree), a, &msg);
}

int CSGTelDevPhoneApi::Call_MPY_CallTransfer(int a)
{
    CHBTrace trace(&traceMPY_CallTransfer);
    trace.info(msgMPY_CallTransfer);
    CTelDevMessage msg(this, idMPY_CallTransfer);
    return send(lookup(nameMPY_CallTransfer), a, &msg);
}

int CSGTelDevPhoneApi::Call_MPY_Replace(int a)
{
    CHBTrace trace(&traceMPY_Replace);
    trace.info(msgMPY_Replace);
    CTelDevMessage msg(this, idMPY_Replace);
    return send(lookup(nameMPY_Replace), a, &msg);
}

int CSGTelDevPhoneApi::Call_MPY_Reject(int a)
{
    CHBTrace trace(&traceMPY_Reject);
    trace.info(msgMPY_Reject);
    CTelDevMessage msg(this, idMPY_Reject);
    return send(lookup(nameMPY_Reject), a, &msg);
}

int CSGTelDevPhoneApi::Call_MPY_Conference(int a)
{
    CHBTrace trace(&traceMPY_Conference);
    trace.info(msgMPY_Conference);
    CTelDevMessage msg(this, idMPY_Conference);
    return send(lookup(nameMPY_Conference), a, &msg);
}

int CSGTelDevPhoneApi::Call_MPY_Swap(int a)
{
    CHBTrace trace(&traceMPY_Swap);
    trace.info(msgMPY_Swap);
    CTelDevMessage msg(this, idMPY_Swap);
    return send(lookup(nameMPY_Swap), a, &msg);
}

int CSGTelDevPhoneApi::Call_RH_Reject(int a)
{
    CHBTrace trace(&traceRH_Reject);
    trace.info(msgRH_Reject);
    CTelDevMessage msg(this, idRH_Reject);
    return send(lookup(nameRH_Reject), a, &msg);
}

int CSGTelDevPhoneApi::Call_RH_Accept(int a)
{
    CHBTrace trace(&traceRH_Accept);
    trace.info(msgRH_Accept);
    CTelDevMessage msg(this, idRH_Accept);
    return send(lookup(nameRH_Accept), a, &msg);
}

int CSGTelDevPhoneApi::Call_RH_Hold(int a)
{
    CHBTrace trace(&traceRH_Hold);
    trace.info(msgRH_Hold);
    CTelDevMessage msg(this, idRH_Hold);
    return send(lookup(nameRH_Hold), a, &msg);
}

int CSGTelDevPhoneApi::Call_Resume(int a)
{
    CHBTrace trace(&traceResume);
    trace.info(msgResume);
    CTelDevMessage msg(this, idResume);
    return send(lookup(nameResume), a, &msg);
}

int CSGTelDevPhoneApi::Call_Hold(int a)
{
    CHBTrace trace(&traceHold);
    trace.info(msgHold);
    CTelDevMessage msg(this, idHold);
    return send(lookup(nameHold), a, &msg);
}

int CSGTelDevPhoneApi::Call_Accept(int a)
{
    CHBTrace trace(&traceAccept);
    trace.info(msgAccept);
    CTelDevMessage msg(this, idAccept);
    return send(lookup(nameAccept), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetRegisterState(int a)
{
    CHBTrace trace(&traceGetRegisterState);
    trace.info(msgGetRegisterState);
    CTelDevMessage msg(this, idGetRegisterState);
    return send(lookup(nameGetRegisterState), a, &msg);
}

int CSGTelDevPhoneApi::Call_HangupAll(int a)
{
    CHBTrace trace(&traceHangupAll);
    trace.info(msgHangupAll);
    CTelDevMessage msg(this, idHangupAll);
    return send(lookup(nameHangupAll), a, &msg);
}

int CSGTelDevPhoneApi::Call_ReadProductionData(int a)
{
    CHBTrace trace(&traceReadProductionData);
    trace.info(msgReadProductionData);
    CTelDevMessage msg(this, idReadProductionData);
    return send(lookup(nameReadProductionData), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetMuteState(int a)
{
    CHBTrace trace(&traceGetMuteState);
    trace.info(msgGetMuteState);
    CTelDevMessage msg(this, idGetMuteState);
    return send(lookup(nameGetMuteState), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetMobileStandard(int a)
{
    CHBTrace trace(&traceGetMobileStandard);
    trace.info(msgGetMobileStandard);
    CTelDevMessage msg(this, idGetMobileStandard);
    return send(lookup(nameGetMobileStandard), a, &msg);
}

int CSGTelDevPhoneApi::Call_ReadIMEI(int a)
{
    CHBTrace trace(&traceReadIMEI);
    trace.info(msgReadIMEI);
    CTelDevMessage msg(this, idReadIMEI);
    return send(lookup(nameReadIMEI), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetSupportedFeatures(int a)
{
    CHBTrace trace(&traceGetSupportedFeatures);
    trace.info(msgGetSupportedFeatures);
    CTelDevMessage msg(this, idGetSupportedFeatures);
    return send(lookup(nameGetSupportedFeatures), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetCallList(int a)
{
    CHBTrace trace(&traceGetCallList);
    trace.info(msgGetCallList);
    CTelDevMessage msg(this, idGetCallList);
    return send(lookup(nameGetCallList), a, &msg);
}

int CSGTelDevPhoneApi::Call_ReadRingtoneProperties(int a)
{
    CHBTrace trace(&traceReadRingtoneProperties);
    trace.info(msgReadRingtoneProperties);
    CTelDevMessage msg(this, idReadRingtoneProperties);
    return send(lookup(nameReadRingtoneProperties), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetDriverInfo(int a)
{
    CHBTrace trace(&traceGetDriverInfo);
    trace.info(msgGetDriverInfo);
    CTelDevMessage msg(this, idGetDriverInfo);
    return send(lookup(nameGetDriverInfo), a, &msg);
}

int CSGTelDevPhoneApi::Call_RestoreFactorySettings(int a)
{
    CHBTrace trace(&traceRestoreFactorySettings);
    trace.info(msgRestoreFactorySettings);
    CTelDevMessage msg(this, idRestoreFactorySettings);
    return send(lookup(nameRestoreFactorySettings), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetTemperature(int a)
{
    CHBTrace trace(&traceGetTemperature);
    trace.info(msgGetTemperature);
    CTelDevMessage msg(this, idGetTemperature);
    return send(lookup(nameGetTemperature), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetNetworkOperator(int a)
{
    CHBTrace trace(&traceGetNetworkOperator);
    trace.info(msgGetNetworkOperator);
    CTelDevMessage msg(this, idGetNetworkOperator);
    return send(lookup(nameGetNetworkOperator), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetHFPVersion(int a)
{
    CHBTrace trace(&traceGetHFPVersion);
    trace.info(msgGetHFPVersion);
    CTelDevMessage msg(this, idGetHFPVersion);
    return send(lookup(nameGetHFPVersion), a, &msg);
}

int CSGTelDevPhoneApi::Call_DiagAntenna(int a)
{
    CHBTrace trace(&traceDiagAntenna);
    trace.info(msgDiagAntenna);
    CTelDevMessage msg(this, idDiagAntenna);
    return send(lookup(nameDiagAntenna), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetPINCount(int a)
{
    CHBTrace trace(&traceGetPINCount);
    trace.info(msgGetPINCount);
    CTelDevMessage msg(this, idGetPINCount);
    return send(lookup(nameGetPINCount), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetLocalSIMState(int a)
{
    CHBTrace trace(&traceGetLocalSIMState);
    trace.info(msgGetLocalSIMState);
    CTelDevMessage msg(this, idGetLocalSIMState);
    return send(lookup(nameGetLocalSIMState), a, &msg);
}

int CSGTelDevPhoneApi::Call_GetTempState(int a)
{
    CHBTrace trace(&traceGetTempState);
    trace.info(msgGetTempState);
    CTelDevMessage msg(this, idGetTempState);
    return send(lookup(nameGetTempState), a, &msg);
}
