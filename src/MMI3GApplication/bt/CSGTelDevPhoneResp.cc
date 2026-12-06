/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgRespSetRingtone[] __asm__("s_0952f188");
extern const char msgRespSetDriverMode[] __asm__("s_0952f590");
extern const char msgRespWriteProductionData[] __asm__("s_0952f6a4");
extern const char msgRespSS_CallWaiting[] __asm__("s_0952f290");
extern const char msgRespSS_CLIR[] __asm__("s_0952f2dc");
extern const char msgRespSS_CallForward[] __asm__("s_0952f43c");
extern const char msgRespUnlock[] __asm__("s_0952f4d0");
extern const char msgRespGetTemperature[] __asm__("s_0952f04c");
extern const char msgRespGetHFPVersion[] __asm__("s_0952ecd8");
extern const char msgRespDiagAntenna[] __asm__("s_0952ec68");
extern const char msgRespGetPINCount[] __asm__("s_0952ebf0");
extern const char msgRespGetMobileStandard[] __asm__("s_0952eb34");
extern const char msgRespGetMuteState[] __asm__("s_0952f5d0");
extern const char msgRespGetRegisterState[] __asm__("s_0952f614");
extern const char msgRespGetHandsfree[] __asm__("s_0952eb80");
extern const CHBTraceInfo traceTelDevPhoneHandsfree __asm__("d_09cddc98");
extern const char msgRespGetTempState[] __asm__("s_0952ea78");
extern const char msgRespReadProductionData[] __asm__("s_0952f714");
extern const char msgRespReadIMEI[] __asm__("s_0952f48c");
extern const char msgRespMemoryDial[] __asm__("s_0952f938");
extern const char msgRespHangup[] __asm__("s_0952f7f4");
extern const char msgRespHangupAll[] __asm__("s_0952f85c");
extern const char msgRespAccept[] __asm__("s_0952f8c4");
extern const char msgRespHold[] __asm__("s_0952f9ac");
extern const char msgRespResume[] __asm__("s_0952fa0c");
extern const char msgRespRH_Hold[] __asm__("s_0952fa74");
extern const char msgRespRH_Accept[] __asm__("s_0952fadc");
extern const char msgRespRH_Reject[] __asm__("s_0952fb48");
extern const char msgRespMPY_Swap[] __asm__("s_0952fbb4");
extern const char msgRespMPY_Conference[] __asm__("s_0952fc20");
extern const char msgRespMPY_Reject[] __asm__("s_0952fc90");
extern const char msgRespMPY_Replace[] __asm__("s_0952fd00");
extern const char msgRespMPY_Select[] __asm__("s_0952fd7c");
extern const char msgRespMPY_CallTransfer[] __asm__("s_0952fdf0");


void CSGTelDevPhone::Resp_Hangup(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespHangup, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 4))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_HangupAll(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespHangupAll, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 8))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_Accept(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespAccept, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 12))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_Hold(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespHold, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 20))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_Resume(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespResume, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 24))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_RH_Hold(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespRH_Hold, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 28))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_RH_Accept(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespRH_Accept, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 32))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_RH_Reject(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespRH_Reject, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 36))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MPY_Swap(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMPY_Swap, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 40))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MPY_Conference(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMPY_Conference, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 44))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MPY_Reject(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMPY_Reject, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 48))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MPY_Replace(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMPY_Replace, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 52))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MPY_Select(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMPY_Select, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 56))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MPY_CallTransfer(const int &result, const int &reason, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMPY_CallTransfer, gcf, result, reason);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, result, gcf);
    (*(CbFn *)(vt + 60))(callbacks(), &code, &reason);
}

void CSGTelDevPhone::Resp_MemoryDial(const int &a, const int &b, const int &c, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespMemoryDial, gcf, a, b, c);
    char *vt = *(char **)callbacks() + 0x17c;
    int code = (*(MapFn *)(*(char **)this + 0x17c + 84))(this, b, gcf);
    (*(CbFn4 *)(vt + 16))(callbacks(), &a, &code, &c);
}

void CSGTelDevPhone::Resp_SetRingtone(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespSetRingtone, result, gcf);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 28))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_SetDriverMode(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespSetDriverMode, gcf, result);
    char *vt = *(char **)callbacks() + 0x13c;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 48))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_WriteProductionData(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespWriteProductionData, gcf, result);
    char *vt = *(char **)callbacks() + 0x13c;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 56))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_SS_CallWaiting(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespSS_CallWaiting);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 36))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_SS_CLIR(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespSS_CLIR);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 44))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_SS_CallForward(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespSS_CallForward);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 60))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_Unlock(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespUnlock);
    char *vt = *(char **)callbacks() + 0x13c;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn1 *)(vt + 12))(callbacks(), &code);
}

void CSGTelDevPhone::Resp_GetTemperature(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetTemperature, value, result, gcf);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn *)(vt + 8))(callbacks(), &code, &value);
}

void CSGTelDevPhone::Resp_GetHFPVersion(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetHFPVersion, value, result, gcf);
    char *vt = *(char **)callbacks() + 0xfc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn *)(vt + 16))(callbacks(), &code, &value);
}

void CSGTelDevPhone::Resp_DiagAntenna(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespDiagAntenna, value, result, gcf);
    char *vt = *(char **)callbacks() + 0xbc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFn *)(vt + 60))(callbacks(), &code, &value);
}

void CSGTelDevPhone::Resp_GetPINCount(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetPINCount, value, result, gcf);
    char *vt = *(char **)callbacks() + 0xbc;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    int copy = value;
    (*(CbFn *)(vt + 56))(callbacks(), &code, &copy);
}

void CSGTelDevPhone::Resp_GetMobileStandard(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetMobileStandard, value, gcf);
    if (result == 0 && gcf == 0) {
        (*(CbFn1 *)(*(char **)callbacks() + 60))(callbacks(), &value);
    } else {
        int zero = 0;
        (*(CbFn1 *)(*(char **)callbacks() + 60))(callbacks(), &zero);
    }
}

void CSGTelDevPhone::Resp_GetMuteState(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetMuteState, value, gcf);
    if (result == 0 && gcf == 0) {
        (*(CbFn1 *)(*(char **)callbacks() + 64))(callbacks(), &value);
    } else {
        int zero = 0;
        (*(CbFn1 *)(*(char **)callbacks() + 64))(callbacks(), &zero);
    }
}

void CSGTelDevPhone::Resp_GetRegisterState(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetRegisterState, value, gcf, result);
    if (result == 0 && gcf == 0) {
        (*(CbFn1 *)(*(char **)callbacks() + 68))(callbacks(), &value);
    } else {
        int zero = 0;
        (*(CbFn1 *)(*(char **)callbacks() + 68))(callbacks(), &zero);
    }
}

void CSGTelDevPhone::Resp_GetHandsfree(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhoneHandsfree);
    trace.info(msgRespGetHandsfree, gcf, value, result);
    if (gcf == 0 && result == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 72))(callbacks(), &value);
}

void CSGTelDevPhone::Resp_GetTempState(const int &value, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespGetTempState, value, result, gcf);
    if (result == 0 && gcf == 0) {
        (*(CbFn1 *)(*(char **)callbacks() + 36))(callbacks(), &value);
    } else {
        int zero = 0;
        (*(CbFn1 *)(*(char **)callbacks() + 36))(callbacks(), &zero);
    }
}

void CSGTelDevPhone::Resp_ReadProductionData(const CHBString &data, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespReadProductionData, data.c_str(), gcf, result);
    char *vt = *(char **)callbacks() + 0x13c;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFnS *)(vt + 60))(callbacks(), &data, &code);
}

void CSGTelDevPhone::Resp_ReadIMEI(const CHBString &imei, const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespReadIMEI);
    char *vt = *(char **)callbacks() + 0x13c;
    int code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf);
    (*(CbFnI *)(vt + 4))(callbacks(), &code, &imei);
}
