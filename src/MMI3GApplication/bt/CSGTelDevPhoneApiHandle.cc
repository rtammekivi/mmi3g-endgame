/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_084ac4e4C1Ev=0x084ac4e4 _ZN13CArg_084ac4e4D1Ev=0x084ac50c _ZN13CArg_084ac52cC1Ev=0x084ac52c _ZN13CArg_084ac52cD1Ev=0x084ac554 _ZN13CArg_084ac68cC1Ev=0x084ac68c _ZN13CArg_084ac68cD1Ev=0x084ac6b4 _ZN13CArg_084acae4C1Ev=0x084acae4 _ZN13CArg_084acae4D1Ev=0x084acb0c _ZN13CArg_084acda0C1Ev=0x084acda0 _ZN13CArg_084acda0D1Ev=0x084acdc8 _ZN13CArg_084ad300C1Ev=0x084ad300 _ZN13CArg_084ad300D1Ev=0x084ad328 _ZN13CArg_084ad938C1Ev=0x084ad938 _ZN13CArg_084ad938D1Ev=0x084ad960 _ZN13CArg_084ada88C1Ev=0x084ada88 _ZN13CArg_084ada88D1Ev=0x084adab0 _ZN13CArg_084af038C1Ev=0x084af038 _ZN13CArg_084af038D1Ev=0x084af060 _ZN13CArg_084af72cC1Ev=0x084af72c _ZN13CArg_084af72cD1Ev=0x084af754 _ZN13CArg_084af774C1Ev=0x084af774 _ZN13CArg_084af774D1Ev=0x084af79c _ZN13CArg_084af9f4C1Ev=0x084af9f4 _ZN13CArg_084af9f4D1Ev=0x084ad5e8 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_084ac4e4 {
public:
    CArg_084ac4e4();
    ~CArg_084ac4e4();
    int value() __asm__("FUN_084ac574");

private:
    char m_0[12];
};

class CArg_084ac52c {
public:
    CArg_084ac52c();
    ~CArg_084ac52c();
    int value() __asm__("FUN_084ac584");

private:
    char m_0[12];
};

class CArg_084ac68c {
public:
    CArg_084ac68c();
    ~CArg_084ac68c();
    int value() __asm__("FUN_084ac6d4");

private:
    char m_0[12];
};

class CArg_084acae4 {
public:
    CArg_084acae4();
    ~CArg_084acae4();
    int value() __asm__("FUN_084acb2c");

private:
    char m_0[12];
};

class CArg_084acda0 {
public:
    CArg_084acda0();
    ~CArg_084acda0();
    int value() __asm__("FUN_084acde8");

private:
    char m_0[12];
};

class CArg_084ad300 {
public:
    CArg_084ad300();
    ~CArg_084ad300();
    int value() __asm__("FUN_084ad348");

private:
    char m_0[12];
};

class CArg_084ad938 {
public:
    CArg_084ad938();
    ~CArg_084ad938();
    int value() __asm__("FUN_084ad980");

private:
    char m_0[12];
};

class CArg_084ada88 {
public:
    CArg_084ada88();
    ~CArg_084ada88();
    int value() __asm__("FUN_084adad0");

private:
    char m_0[12];
};

class CArg_084af038 {
public:
    CArg_084af038();
    ~CArg_084af038();
    int value() __asm__("FUN_084af080");

private:
    char m_0[12];
};

class CArg_084af72c {
public:
    CArg_084af72c();
    ~CArg_084af72c();
    int value() __asm__("FUN_084af7bc");

private:
    char m_0[12];
};

class CArg_084af774 {
public:
    CArg_084af774();
    ~CArg_084af774();
    int value() __asm__("FUN_084af7cc");

private:
    char m_0[12];
};

class CArg_084af9f4 {
public:
    CArg_084af9f4();
    ~CArg_084af9f4();
    int value() __asm__("FUN_084afa1c");

private:
    char m_0[12];
};

class CSGTelDevPhoneApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Resp_GetTempState(const int &, const int &, int, int);
    virtual void Resp_GetLocalSIMState(const int &, const int &, int, int);
    virtual void Resp_GetPINCount(const int &, const int &, int, int);
    virtual void s8();
    virtual void Resp_GetHFPVersion(const int &, const int &, int, int);
    virtual void Resp_GetNetworkOperator(const CHBString &, const CHBString &, const CHBString &, const int &, const int &, int, int);
    virtual void Resp_GetTemperature(const int &, const int &, int, int);
    virtual void Resp_SelectNetworkOperator(const int &, const int &, int, int);
    virtual void s13();
    virtual void s14();
    virtual void Resp_GetDriverInfo(const CHBString &, const CHBString &, const int &, int, int);
    virtual void Resp_ReadRingtoneProperties(const int &, const int &, const int &, const int &, const int &, int, int);
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void Resp_GetExtendedReleaseCause(const int &, const int &, int, int);
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void Resp_ReadIMEI(const CHBString &, const int &, int, int);
    virtual void s27();
    virtual void Resp_GetMobileStandard(const int &, const int &, int, int);
    virtual void Resp_GetMuteState(const int &, const int &, int, int);
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void Resp_ReadProductionData(const CHBString &, const int &, int, int);
    virtual void Resp_Dial(const int &, const int &, const int &, int, int);
    virtual void Resp_Hangup(const int &, const int &, int, int);
    virtual void Resp_HangupAll(const int &, const int &, int, int);
    virtual void s37();
    virtual void Resp_Accept(const int &, const int &, int, int);
    virtual void Resp_MemoryDial(const int &, const int &, const int &, int, int);
    virtual void Resp_Hold(const int &, const int &, int, int);
    virtual void Resp_Resume(const int &, const int &, int, int);
    virtual void Resp_RH_Hold(const int &, const int &, int, int);
    virtual void Resp_RH_Accept(const int &, const int &, int, int);
    virtual void Resp_RH_Reject(const int &, const int &, int, int);
    virtual void Resp_MPY_Swap(const int &, const int &, int, int);
    virtual void Resp_MPY_Conference(const int &, const int &, int, int);
    virtual void Resp_MPY_Reject(const int &, const int &, int, int);
    virtual void Resp_MPY_Replace(const int &, const int &, int, int);
    virtual void Resp_MPY_Select(const int &, const int &, int, int);
    virtual void Resp_MPY_CallTransfer(const int &, const int &, int, int);
    virtual void Resp_GetHandsfree(const int &, const int &, int, int);
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void Resp_PhoneEvNetworkoperator(const CHBString &, const CHBString &, const CHBString &, const int &, int);
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void Resp_PhoneEvFacilityLock(const int &, const int &, const int &, int);
    void HandleResp_GetTempState(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ac594");
    void HandleResp_GetLocalSIMState(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ac6e4");
    void HandleResp_GetPINCount(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ac7dc");
    void HandleResp_GetHFPVersion(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aca08");
    void HandleResp_GetNetworkOperator(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084acb3c");
    void HandleResp_GetTemperature(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084accc4");
    void HandleResp_SelectNetworkOperator(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084acdf8");
    void HandleResp_GetDriverInfo(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084acff4");
    void HandleResp_ReadRingtoneProperties(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ad10c");
    void HandleResp_GetExtendedReleaseCause(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ad358");
    void HandleResp_ReadIMEI(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ad780");
    void HandleResp_GetMobileStandard(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ad990");
    void HandleResp_GetMuteState(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084adae0");
    void HandleResp_ReadProductionData(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084addfc");
    void HandleResp_Dial(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084adee8");
    void HandleResp_Hangup(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae010");
    void HandleResp_HangupAll(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae108");
    void HandleResp_Accept(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae350");
    void HandleResp_MemoryDial(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae448");
    void HandleResp_Hold(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae570");
    void HandleResp_Resume(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae668");
    void HandleResp_RH_Hold(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae760");
    void HandleResp_RH_Accept(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae858");
    void HandleResp_RH_Reject(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084ae950");
    void HandleResp_MPY_Swap(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aea48");
    void HandleResp_MPY_Conference(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aeb40");
    void HandleResp_MPY_Reject(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aec38");
    void HandleResp_MPY_Replace(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aed38");
    void HandleResp_MPY_Select(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aee38");
    void HandleResp_MPY_CallTransfer(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084aef38");
    void HandleResp_GetHandsfree(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084af090");
    void HandleEvnt_PhoneEvNetworkoperator(CBSSArgs *msg) __asm__("FUN_084af484");
    void HandleEvnt_PhoneEvFacilityLock(CBSSArgs *msg) __asm__("FUN_084afa2c");
};

extern const CHBTraceInfo trace_GetTempState __asm__("d_09cde22c");
extern const char msg_GetTempState[] __asm__("s_09532318");
extern const char name_09532358[] __asm__("s_09532358");
extern const char name_09532364[] __asm__("s_09532364");
extern const CHBTraceInfo trace_GetLocalSIMState __asm__("d_09cde214");
extern const char msg_GetLocalSIMState[] __asm__("s_0953236c");
extern const char name_095323b0[] __asm__("s_095323b0");
extern const CHBTraceInfo trace_GetPINCount __asm__("d_09cde1fc");
extern const char msg_GetPINCount[] __asm__("s_095323c0");
extern const char name_09532400[] __asm__("s_09532400");
extern const CHBTraceInfo trace_GetHFPVersion __asm__("d_09cde1cc");
extern const char msg_GetHFPVersion[] __asm__("s_09532454");
extern const char name_09532494[] __asm__("s_09532494");
extern const CHBTraceInfo trace_GetNetworkOperator __asm__("d_09cde1b4");
extern const char msg_GetNetworkOperator[] __asm__("s_095324a0");
extern const char name_095324e4[] __asm__("s_095324e4");
extern const char name_095324ec[] __asm__("s_095324ec");
extern const char name_095324f4[] __asm__("s_095324f4");
extern const char name_09532500[] __asm__("s_09532500");
extern const CHBTraceInfo trace_GetTemperature __asm__("d_09cde19c");
extern const char msg_GetTemperature[] __asm__("s_09532508");
extern const char name_09532548[] __asm__("s_09532548");
extern const CHBTraceInfo trace_SelectNetworkOperator __asm__("d_09cde184");
extern const char msg_SelectNetworkOperator[] __asm__("s_09532554");
extern const char name_0953259c[] __asm__("s_0953259c");
extern const CHBTraceInfo trace_GetDriverInfo __asm__("d_09cde13c");
extern const char msg_GetDriverInfo[] __asm__("s_095325ec");
extern const char name_0953262c[] __asm__("s_0953262c");
extern const CHBTraceInfo trace_ReadRingtoneProperties __asm__("d_09cde124");
extern const char msg_ReadRingtoneProperties[] __asm__("s_09532634");
extern const char name_0953267c[] __asm__("s_0953267c");
extern const char name_09532688[] __asm__("s_09532688");
extern const char name_09532694[] __asm__("s_09532694");
extern const char name_095326a0[] __asm__("s_095326a0");
extern const CHBTraceInfo trace_GetExtendedReleaseCause __asm__("d_09cde0c4");
extern const char msg_GetExtendedReleaseCause[] __asm__("s_095326ec");
extern const char name_09532738[] __asm__("s_09532738");
extern const CHBTraceInfo trace_ReadIMEI __asm__("d_09cde034");
extern const char msg_ReadIMEI[] __asm__("s_09532844");
extern const char name_09532880[] __asm__("s_09532880");
extern const CHBTraceInfo trace_GetMobileStandard __asm__("d_09cde004");
extern const char msg_GetMobileStandard[] __asm__("s_095328c0");
extern const char name_09532904[] __asm__("s_09532904");
extern const CHBTraceInfo trace_GetMuteState __asm__("d_09cddfec");
extern const char msg_GetMuteState[] __asm__("s_09532914");
extern const char name_09532954[] __asm__("s_09532954");
extern const CHBTraceInfo trace_ReadProductionData __asm__("d_09cddf8c");
extern const char msg_ReadProductionData[] __asm__("s_09532a28");
extern const char name_09532a6c[] __asm__("s_09532a6c");
extern const CHBTraceInfo trace_Dial __asm__("d_09cddf74");
extern const char msg_Dial[] __asm__("s_09532a74");
extern const char name_09532aac[] __asm__("s_09532aac");
extern const CHBTraceInfo trace_Hangup __asm__("d_09cddf5c");
extern const char msg_Hangup[] __asm__("s_09532ab4");
extern const CHBTraceInfo trace_HangupAll __asm__("d_09cddf44");
extern const char msg_HangupAll[] __asm__("s_09532aec");
extern const CHBTraceInfo trace_Accept __asm__("d_09cddf14");
extern const char msg_Accept[] __asm__("s_09532b7c");
extern const CHBTraceInfo trace_MemoryDial __asm__("d_09cddefc");
extern const char msg_MemoryDial[] __asm__("s_09532bb4");
extern const CHBTraceInfo trace_Hold __asm__("d_09cddee4");
extern const char msg_Hold[] __asm__("s_09532bf0");
extern const CHBTraceInfo trace_Resume __asm__("d_09cddecc");
extern const char msg_Resume[] __asm__("s_09532c28");
extern const CHBTraceInfo trace_RH_Hold __asm__("d_09cddeb4");
extern const char msg_RH_Hold[] __asm__("s_09532c60");
extern const CHBTraceInfo trace_RH_Accept __asm__("d_09cdde9c");
extern const char msg_RH_Accept[] __asm__("s_09532c9c");
extern const CHBTraceInfo trace_RH_Reject __asm__("d_09cdde84");
extern const char msg_RH_Reject[] __asm__("s_09532cd8");
extern const CHBTraceInfo trace_MPY_Swap __asm__("d_09cdde6c");
extern const char msg_MPY_Swap[] __asm__("s_09532d14");
extern const CHBTraceInfo trace_MPY_Conference __asm__("d_09cdde54");
extern const char msg_MPY_Conference[] __asm__("s_09532d50");
extern const CHBTraceInfo trace_MPY_Reject __asm__("d_09cdde3c");
extern const char msg_MPY_Reject[] __asm__("s_09532d90");
extern const CHBTraceInfo trace_MPY_Replace __asm__("d_09cdde24");
extern const char msg_MPY_Replace[] __asm__("s_09532dcc");
extern const CHBTraceInfo trace_MPY_Select __asm__("d_09cdde0c");
extern const char msg_MPY_Select[] __asm__("s_09532e0c");
extern const CHBTraceInfo trace_MPY_CallTransfer __asm__("d_09cdddf4");
extern const char msg_MPY_CallTransfer[] __asm__("s_09532e48");
extern const CHBTraceInfo trace_GetHandsfree __asm__("d_09cddddc");
extern const char msg_GetHandsfree[] __asm__("s_09532e8c");
extern const CHBTraceInfo trace_PhoneEvNetworkoperator __asm__("d_09cddd94");
extern const char msg_PhoneEvNetworkoperator[] __asm__("s_09532fb0");
extern const CHBTraceInfo trace_PhoneEvFacilityLock __asm__("d_09cddd40");
extern const char msg_PhoneEvFacilityLock[] __asm__("s_095330bc");
extern const char name_095330f0[] __asm__("s_095330f0");
extern const char name_095330fc[] __asm__("s_095330fc");
extern const char name_09533088[] __asm__("s_09533088");

void CSGTelDevPhoneApi::HandleResp_GetTempState(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetTempState);
    trace.info(msg_GetTempState, gcf);
    CArg_084ac4e4 a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532358, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetTempState(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetLocalSIMState(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetLocalSIMState);
    trace.info(msg_GetLocalSIMState, gcf);
    CArg_084ac68c a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_095323b0, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetLocalSIMState(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetPINCount(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetPINCount);
    trace.info(msg_GetPINCount, gcf);
    int v0 = 0;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_09532400, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_GetPINCount(v0, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetHFPVersion(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetHFPVersion);
    trace.info(msg_GetHFPVersion, gcf);
    int v0 = 0;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_09532494, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_GetHFPVersion(v0, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetNetworkOperator(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetNetworkOperator);
    trace.info(msg_GetNetworkOperator, gcf);
    CHBString s0;
    CHBString s1;
    CHBString s2;
    CArg_084acae4 a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(name_095324e4, &s0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(name_095324ec, &s1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->getString(name_095324f4, &s2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && msg->getArg(name_09532500, &a0))
            ok3 = 1;
        int good3 = ok3 != 0;
        if (!good3 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetNetworkOperator(s0, s1, s2, a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetTemperature(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetTemperature);
    trace.info(msg_GetTemperature, gcf);
    int v0 = 0;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_09532548, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_GetTemperature(v0, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_SelectNetworkOperator(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_SelectNetworkOperator);
    trace.info(msg_SelectNetworkOperator, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_SelectNetworkOperator(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetDriverInfo(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetDriverInfo);
    trace.info(msg_GetDriverInfo, gcf);
    CHBString s0;
    CHBString s1;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(name_095324ec, &s0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(name_0953262c, &s1))
            ok1 = 1;
        int good1 = ok1 != 0;
        if (!good1 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_GetDriverInfo(s0, s1, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_ReadRingtoneProperties(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_ReadRingtoneProperties);
    trace.info(msg_ReadRingtoneProperties, gcf);
    int v0 = 0;
    int v1 = 0;
    int v2 = 0;
    int v3 = 0;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_0953267c, &v0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getInt(name_09532688, &v1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && msg->getInt(name_09532694, &v2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && msg->getInt(name_095326a0, &v3))
            ok3 = 1;
        int good3 = ok3 != 0;
        if (!good3 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_ReadRingtoneProperties(v0, v1, v2, v3, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetExtendedReleaseCause(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetExtendedReleaseCause);
    trace.info(msg_GetExtendedReleaseCause, gcf);
    CArg_084ad300 a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532738, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetExtendedReleaseCause(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_ReadIMEI(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_ReadIMEI);
    trace.info(msg_ReadIMEI, gcf);
    CHBString s0;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(name_09532880, &s0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_ReadIMEI(s0, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetMobileStandard(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetMobileStandard);
    trace.info(msg_GetMobileStandard, gcf);
    CArg_084ad938 a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532904, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetMobileStandard(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetMuteState(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetMuteState);
    trace.info(msg_GetMuteState, gcf);
    CArg_084ada88 a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532954, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetMuteState(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_ReadProductionData(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_ReadProductionData);
    trace.info(msg_ReadProductionData, gcf);
    CHBString s0;
    CArg_084ac52c a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(name_09532a6c, &s0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a0))
            gcf = 1;
    }
    Resp_ReadProductionData(s0, a0.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_Dial(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Dial);
    trace.info(msg_Dial, gcf);
    int v0 = 0;
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_09532aac, &v0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getArg(name_09532364, &a0))
            ok1 = 1;
        int good1 = ok1 != 0;
        if (!good1 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_Dial(v0, a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_Hangup(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Hangup);
    trace.info(msg_Hangup, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_Hangup(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_HangupAll(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_HangupAll);
    trace.info(msg_HangupAll, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_HangupAll(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_Accept(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Accept);
    trace.info(msg_Accept, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_Accept(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MemoryDial(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MemoryDial);
    trace.info(msg_MemoryDial, gcf);
    int v0 = 0;
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_09532aac, &v0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getArg(name_09532364, &a0))
            ok1 = 1;
        int good1 = ok1 != 0;
        if (!good1 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MemoryDial(v0, a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_Hold(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Hold);
    trace.info(msg_Hold, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_Hold(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_Resume(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Resume);
    trace.info(msg_Resume, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_Resume(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_RH_Hold(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_RH_Hold);
    trace.info(msg_RH_Hold, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_RH_Hold(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_RH_Accept(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_RH_Accept);
    trace.info(msg_RH_Accept, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_RH_Accept(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_RH_Reject(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_RH_Reject);
    trace.info(msg_RH_Reject, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_RH_Reject(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MPY_Swap(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MPY_Swap);
    trace.info(msg_MPY_Swap, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MPY_Swap(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MPY_Conference(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MPY_Conference);
    trace.info(msg_MPY_Conference, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MPY_Conference(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MPY_Reject(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MPY_Reject);
    trace.info(msg_MPY_Reject, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MPY_Reject(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MPY_Replace(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MPY_Replace);
    trace.info(msg_MPY_Replace, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MPY_Replace(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MPY_Select(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MPY_Select);
    trace.info(msg_MPY_Select, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MPY_Select(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_MPY_CallTransfer(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_MPY_CallTransfer);
    trace.info(msg_MPY_CallTransfer, gcf);
    CArg_084ac52c a0;
    CArg_084acda0 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532364, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953259c, &a1))
            gcf = 1;
    }
    Resp_MPY_CallTransfer(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleResp_GetHandsfree(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetHandsfree);
    trace.info(msg_GetHandsfree, gcf);
    CArg_084af038 a0;
    CArg_084ac52c a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09532500, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_09532364, &a1))
            gcf = 1;
    }
    Resp_GetHandsfree(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevPhoneApi::HandleEvnt_PhoneEvNetworkoperator(CBSSArgs *msg)
{
    CHBTrace trace(&trace_PhoneEvNetworkoperator);
    trace.info(msg_PhoneEvNetworkoperator);
    int gcf = 0;
    CHBString s0;
    CHBString s1;
    CHBString s2;
    CArg_084acae4 a0;
    int ok0 = 0;
    if (msg->getString(name_095324e4, &s0))
        ok0 = 1;
    int ok1 = 0;
    if (ok0 && msg->getString(name_095324ec, &s1))
        ok1 = 1;
    int ok2 = 0;
    if (ok1 && msg->getString(name_095324f4, &s2))
        ok2 = 1;
    int good2 = ok2 != 0;
    if (!good2 || !msg->getArg(name_09532500, &a0))
        gcf = 1;
    Resp_PhoneEvNetworkoperator(s0, s1, s2, a0.value(), gcf);
}

void CSGTelDevPhoneApi::HandleEvnt_PhoneEvFacilityLock(CBSSArgs *msg)
{
    CHBTrace trace(&trace_PhoneEvFacilityLock);
    trace.info(msg_PhoneEvFacilityLock);
    int gcf = 0;
    CArg_084af72c a0;
    CArg_084af9f4 a1;
    CArg_084af774 a2;
    int ok0 = 0;
    if (msg->getArg(name_095330f0, &a0))
        ok0 = 1;
    int ok1 = 0;
    if (ok0 && msg->getArg(name_095330fc, &a1))
        ok1 = 1;
    int good1 = ok1 != 0;
    if (!good1 || !msg->getArg(name_09533088, &a2))
        gcf = 1;
    Resp_PhoneEvFacilityLock(a0.value(), a1.value(), a2.value(), gcf);
}
