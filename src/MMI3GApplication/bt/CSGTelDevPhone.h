#ifndef CSGTELDEVPHONE_H
#define CSGTELDEVPHONE_H

#pragma interface

#include "CSGBluetoothApi.h"

class CHBString;
class CSGTelDevPhoneApi;

class CTelDevMessage {
public:
    CTelDevMessage(CSGTelDevPhoneApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevPhoneApi {
public:
    int Call_GetTempState(int a) __asm__("FUN_084b2108");
    int Call_GetLocalSIMState(int a) __asm__("FUN_084b207c");
    int Call_GetNetworkOperator(int a) __asm__("FUN_084b1e4c");
    int Call_RestoreFactorySettings(int a) __asm__("FUN_084b1c78");
    int Call_GetCallList(int a) __asm__("FUN_084b1938");
    int Call_GetSupportedFeatures(int a) __asm__("FUN_084b18ac");
    int Call_GetMobileStandard(int a) __asm__("FUN_084b1794");
    int Call_GetMuteState(int a) __asm__("FUN_084b1708");
    int Call_GetRegisterState(int a) __asm__("FUN_084b1330");
    int Call_GetHandsfree(int a) __asm__("FUN_084b0b28");
    int CallSetRingtoneAndVolume(const int &a, const int &b, int c) __asm__("FUN_084b1a80");
    int CallWriteProductionData(const CHBString &a, int b) __asm__("FUN_084b164c");
    int CallDial(const CHBString &a, int b) __asm__("FUN_084b1504");
    int CallSelectNetworkOperator(const int &a, const int &b, int c) __asm__("FUN_084b2e58");
    int CallReadOperatorList(const int &a, int b) __asm__("FUN_084b1d04");
    int abort(int id) __asm__("FUN_08f73058");
    void setName(const CHBString &s) __asm__("FUN_08f71bc4");
    void clearName() __asm__("FUN_08f71be0");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CTelDevMessage *msg) __asm__("FUN_08f735c8");

public:
    int Call_GetPINCount(int a) __asm__("FUN_084b1ff0");
    int Call_DiagAntenna(int a) __asm__("FUN_084b1f64");
    int Call_GetHFPVersion(int a) __asm__("FUN_084b1ed8");
    int Call_GetDriverInfo(int a) __asm__("FUN_084b1bec");
    int Call_GetTemperature(int a) __asm__("FUN_084b1dc0");
    int Call_ReadRingtoneProperties(int a) __asm__("FUN_084b1b60");
    int Call_ReadIMEI(int a) __asm__("FUN_084b1820");
    int Call_ReadProductionData(int a) __asm__("FUN_084b15c0");
    int Call_HangupAll(int a) __asm__("FUN_084b13bc");
    int Call_Accept(int a) __asm__("FUN_084b12a4");
    int Call_Hold(int a) __asm__("FUN_084b115c");
    int Call_Resume(int a) __asm__("FUN_084b10d0");
    int Call_RH_Hold(int a) __asm__("FUN_084b1044");
    int Call_RH_Accept(int a) __asm__("FUN_084b0fb8");
    int Call_RH_Reject(int a) __asm__("FUN_084b0f2c");
    int Call_MPY_Swap(int a) __asm__("FUN_084b0ea0");
    int Call_MPY_Conference(int a) __asm__("FUN_084b0e14");
    int Call_MPY_Reject(int a) __asm__("FUN_084b0d88");
    int Call_MPY_Replace(int a) __asm__("FUN_084b0cfc");
    int Call_MPY_CallTransfer(int a) __asm__("FUN_084b0bb4");
    int CallReadEmergencyNumbers(const int &a, int b) __asm__("FUN_084b19c4");
    int CallSetDriverMode(const int &a, int b) __asm__("FUN_084b2ff4");
    int CallHangup(const int &a, int b) __asm__("FUN_084b1448");
    int CallMemoryDial(const int &a, int b) __asm__("FUN_084b11e8");
    int CallMPY_Select(const int &a, int b) __asm__("FUN_084b0c40");
    int CallSetMuteState(const int &a, int b) __asm__("FUN_084b2960");
    int CallSS_CallForward(const int &a, const int &b, const int &c, const int &d, const int &e, const int &f, int g) __asm__("FUN_084b620c");
    int CallSS_CallBarring(const int &a, const int &b, const int &c, const int &d, int e) __asm__("FUN_084b63c4");
    int CallSetHandsfree(const int &a, int b) __asm__("FUN_084b27ec");
    int CallSS_CallWaiting(const int &a, const int &b, int c) __asm__("FUN_084b653c");
    int CallSS_CLIR(const int &a, const int &b, int c) __asm__("FUN_084b2ca8");
    int CallSS_Unlock(const int &a, const int &b, int c) __asm__("FUN_084b3168");
};

class CSGTelDevPhone {
public:
    void requestSetRingtoneAndVolume(const int &tone, const int &vol) __asm__("FUN_084a8024");
    void requestWriteProductionData(const CHBString &data) __asm__("FUN_084a8f18");
    void requestDial(const CHBString &number) __asm__("FUN_084a911c");
    void requestSelectNetworkOperator(const int &a, const int &b) __asm__("FUN_084a79cc");
    void requestSelectNetworkOperator_Abort() __asm__("FUN_084a7af8");
    void requestReadOperatorList(const int &a) __asm__("FUN_084a7b88");
    void requestReadOperatorList_Abort() __asm__("FUN_084a7c1c");
    void requestGetPINCount() __asm__("FUN_084a758c");
    void requestGetAntennaStatus() __asm__("FUN_084a7694");
    void requestGetHFPVersion() __asm__("FUN_084a7794");
    void requestGetDriverInfo() __asm__("FUN_084a7894");
    void requestGetTemperature() __asm__("FUN_084a7dfc");
    void requestReadRingtoneProperties() __asm__("FUN_084a7efc");
    void requestSS_ReadIMEI() __asm__("FUN_084a880c");
    void requestReadProductionData() __asm__("FUN_084a9018");
    void requestHangupAll() __asm__("FUN_084a933c");
    void requestAccept() __asm__("FUN_084a943c");
    void requestHold() __asm__("FUN_084a9650");
    void requestResume() __asm__("FUN_084a9750");
    void requestRH_Hold() __asm__("FUN_084a9850");
    void requestRH_Accept() __asm__("FUN_084a9950");
    void requestRH_Reject() __asm__("FUN_084a9a50");
    void requestMPY_Swap() __asm__("FUN_084a9b50");
    void requestMPY_Conference() __asm__("FUN_084a9c50");
    void requestMPY_Reject() __asm__("FUN_084a9d50");
    void requestMPY_Replace() __asm__("FUN_084a9e50");
    void requestMPY_CallTransfer() __asm__("FUN_084aa05c");
    void requestReadEmergencyNumbers(const int &v) __asm__("FUN_084a812c");
    void requestSetDriverMode(const int &v) __asm__("FUN_084a8b84");
    void requestHangup(const int &v) __asm__("FUN_084a9230");
    void requestMemoryDial(const int &v) __asm__("FUN_084a953c");
    void requestMPY_Select(const int &v) __asm__("FUN_084a9f50");
    void requestSetHandsfree(const int &v) __asm__("FUN_084aa15c");
    void requestSS_CallWaiting(const int &a, const int &b) __asm__("FUN_084a8240");
    void requestSS_CLIR(const int &a, const int &b) __asm__("FUN_084a8340");
    void requestSS_CallBarring_Abort() __asm__("FUN_084a8528");
    void requestSetMuteState(const int &v) __asm__("FUN_084a8a04");
    void requestRestoreFactorySettings() __asm__("FUN_084a7cac");
    void requestSS_CallForward(const int &a, const int &b, const int &c, const int &d, const int &e, const int &f) __asm__("FUN_084a86f0");
    void requestSS_CallBarring(const int &a, const int &b, const int &c, const int &d) __asm__("FUN_084a8458");
    void requestSS_Unlock(const int &a, const int &b) __asm__("FUN_084a8904");
    void Resp_SetRingtone(const int &result, int gcf) __asm__("FUN_084a809c");
    void Resp_SetDriverMode(const int &result, int gcf) __asm__("FUN_084a8bf4");
    void Resp_WriteProductionData(const int &result, int gcf) __asm__("FUN_084a8f88");
    void Resp_SS_CallWaiting(const int &result, int gcf) __asm__("FUN_084a82b4");
    void Resp_SS_CLIR(const int &result, int gcf) __asm__("FUN_084a83b4");
    void Resp_SS_CallForward(const int &result, int gcf) __asm__("FUN_084a8780");
    void Resp_Unlock(const int &result, int gcf) __asm__("FUN_084a8978");
    void Resp_ReadEmergencyNumbers(const int &a, const int &b, const int &result, int gcf) __asm__("FUN_084a819c");
    void Resp_RestoreFactorySettings(const int &result, int gcf) __asm__("FUN_084a7d48");
    void Resp_GetDriverInfo(const CHBString &name, const CHBString &version, const int &result, int gcf) __asm__("FUN_084a78f8");
    void Resp_GetTemperature(const int &value, const int &result, int gcf) __asm__("FUN_084a7e60");
    void Resp_GetHFPVersion(const int &value, const int &result, int gcf) __asm__("FUN_084a77f8");
    void Resp_DiagAntenna(const int &value, const int &result, int gcf) __asm__("FUN_084a76f8");
    void Resp_ReadProductionData(const CHBString &data, const int &result, int gcf) __asm__("FUN_084a907c");
    void Resp_ReadIMEI(const CHBString &imei, const int &result, int gcf) __asm__("FUN_084a8870");
    void Resp_GetPINCount(const int &value, const int &result, int gcf) __asm__("FUN_084a75f0");
    void Resp_GetMobileStandard(const int &value, const int &result, int gcf) __asm__("FUN_084a747c");
    void Resp_GetMuteState(const int &value, const int &result, int gcf) __asm__("FUN_084a8df4");
    void Resp_GetRegisterState(const int &value, const int &result, int gcf) __asm__("FUN_084a8e84");
    void Resp_GetHandsfree(const int &value, const int &result, int gcf) __asm__("FUN_084a7508");
    void Resp_GetTempState(const int &value, const int &result, int gcf) __asm__("FUN_084a72dc");
    void Resp_MemoryDial(const int &a, const int &b, const int &c, int gcf) __asm__("FUN_084a95ac");
    void Resp_Hangup(const int &result, const int &reason, int gcf) __asm__("FUN_084a92a0");
    void Resp_HangupAll(const int &result, const int &reason, int gcf) __asm__("FUN_084a93a0");
    void Resp_Accept(const int &result, const int &reason, int gcf) __asm__("FUN_084a94a0");
    void Resp_Hold(const int &result, const int &reason, int gcf) __asm__("FUN_084a96b4");
    void Resp_Resume(const int &result, const int &reason, int gcf) __asm__("FUN_084a97b4");
    void Resp_RH_Hold(const int &result, const int &reason, int gcf) __asm__("FUN_084a98b4");
    void Resp_RH_Accept(const int &result, const int &reason, int gcf) __asm__("FUN_084a99b4");
    void Resp_RH_Reject(const int &result, const int &reason, int gcf) __asm__("FUN_084a9ab4");
    void Resp_MPY_Swap(const int &result, const int &reason, int gcf) __asm__("FUN_084a9bb4");
    void Resp_MPY_Conference(const int &result, const int &reason, int gcf) __asm__("FUN_084a9cb4");
    void Resp_MPY_Reject(const int &result, const int &reason, int gcf) __asm__("FUN_084a9db4");
    void Resp_MPY_Replace(const int &result, const int &reason, int gcf) __asm__("FUN_084a9eb4");
    void Resp_MPY_Select(const int &result, const int &reason, int gcf) __asm__("FUN_084a9fc0");
    void Resp_MPY_CallTransfer(const int &result, const int &reason, int gcf) __asm__("FUN_084aa0c0");
    void Resp_SetHandsfree(const int &result, int gcf) __asm__("FUN_084aa1cc");
    void Resp_Dial(const int &a, const int &b, const int &c, int gcf) __asm__("FUN_084a918c");
    void Resp_SelectNetworkOperator(const int &a, const int &b, int gcf) __asm__("FUN_084a7a4c");
    void Evnt_PhoneEvSuppservice(const int &a, const int &b, int gcf) __asm__("FUN_084aa9d8");
    void Evnt_NetAccessEvNadStatus(const int &value, int gcf) __asm__("FUN_084aa25c");
    void Evnt_PhoneEvTempstate(const int &value, int gcf) __asm__("FUN_084aa2d0");
    void Evnt_PhoneEvCallRelease(const int &value, int gcf) __asm__("FUN_084aa4dc");
    void Evnt_PhoneEvMobilestandard(const int &value, int gcf) __asm__("FUN_084aabb0");
    void Evnt_PhoneEvMuteState(const int &value, int gcf) __asm__("FUN_084aac24");
    void Evnt_PhoneEvRegisterstate(const int &value, int gcf) __asm__("FUN_084aad10");
    void Evnt_PhoneEvImei(const int &value, int gcf) __asm__("FUN_084aa7b8");
    void Evnt_PhoneEvClip(const int &value, int gcf) __asm__("FUN_084aa840");
    void Evnt_PhoneEvColp(const int &value, int gcf) __asm__("FUN_084aa8c8");
    void Evnt_PhoneEvColr(const int &value, int gcf) __asm__("FUN_084aa950");
    void Evnt_PhoneEvCallwaiting(const int &a, const int &b, int gcf) __asm__("FUN_084aa550");
    void Evnt_PhoneEvClir(const int &a, const int &b, int gcf) __asm__("FUN_084aa5e0");
    void Evnt_PhoneEvHandsfree(const int &value, int gcf) __asm__("FUN_084aad84");
    void Evnt_PhoneEvFacilityLock(const int &a, const int &b, const int &c, int gcf) __asm__("FUN_084aa670");
    void Evnt_PhoneEvCallforward(const int &a, const int &b, const int &c, const int &d, const int &e, const int &f, int gcf) __asm__("FUN_084aa718");
    void Evnt_PhoneEvNameVersion(const CHBString &name, const CHBString &version, int gcf) __asm__("FUN_084aa428");
    void Evnt_PhoneEvDump(const CHBString &dump, int gcf) __asm__("FUN_084aac98");
    void Evnt_PhoneEvUssd(const CHBString &data, const int &b, const int &c, int gcf) __asm__("FUN_084aaaa4");

private:
    char *callbacks() { return (char *)this + 20; }

    char m_0[0x1d4];
    CSGTelDevPhoneApi m_api;
    char m_1d5[0x27c - 0x1d5];
    int m_ids[6];
};

typedef int (*MapFn)(CSGTelDevPhone *, int, int);
typedef void (*CbFn4)(void *, const int *, const int *, const int *);
typedef void (*CbFn1)(void *, const int *);
typedef void (*CbFn)(void *, const int *, const int *);
typedef void (*CbFnI)(void *, const int *, const CHBString *);
typedef void (*CbFnS)(void *, const CHBString *, const int *);
typedef void (*CbFnS3)(void *, const CHBString *, const int *, const int *);

#endif
