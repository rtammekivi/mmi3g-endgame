/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_084a19f8C1Ev=0x084a19f8 _ZN13CArg_084a19f8D1Ev=0x084a1a20 _ZN13CArg_084a20b0C1Ev=0x084a20b0 _ZN13CArg_084a20b0D1Ev=0x084a20d8 _ZN13CArg_084a22f8C1Ev=0x084a22f8 _ZN13CArg_084a22f8D1Ev=0x084a1c84 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_084a19f8 {
public:
    CArg_084a19f8();
    ~CArg_084a19f8();
    int value() __asm__("FUN_084a1a40");

private:
    char m_0[12];
};

class CArg_084a20b0 {
public:
    CArg_084a20b0();
    ~CArg_084a20b0();
    int value() __asm__("FUN_084a20f8");

private:
    char m_0[12];
};

class CArg_084a22f8 {
public:
    CArg_084a22f8();
    ~CArg_084a22f8();
    int value() __asm__("FUN_084a2320");

private:
    char m_0[12];
};

class CSGTelDevSMSApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void Resp_Send(const int &, const int &, int, int);
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void Resp_WriteSCA(const int &, int, int);
    virtual void Resp_GetMemState(const int &, const int &, int, int);
    virtual void s18();
    virtual void Resp_SmsReceived(const int &, const int &, int);
    void HandleResp_Send(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084a1afc");
    void HandleResp_WriteSCA(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084a2004");
    void HandleResp_GetMemState(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084a2108");
    void HandleEvnt_SmsReceived(CBSSArgs *msg) __asm__("FUN_084a2330");
};

extern const CHBTraceInfo trace_Send __asm__("d_09cddbcc");
extern const char msg_Send[] __asm__("s_0952ce08");
extern const char name_0952ce3c[] __asm__("s_0952ce3c");
extern const char name_0952ce00[] __asm__("s_0952ce00");
extern const CHBTraceInfo trace_WriteSCA __asm__("d_09cddb54");
extern const char msg_WriteSCA[] __asm__("s_0952cf5c");
extern const CHBTraceInfo trace_GetMemState __asm__("d_09cddb3c");
extern const char msg_GetMemState[] __asm__("s_0952cf94");
extern const char name_0952cfd0[] __asm__("s_0952cfd0");
extern const CHBTraceInfo trace_SmsReceived __asm__("d_09cddb24");
extern const char msg_SmsReceived[] __asm__("s_0952d01c");
extern const char name_0952d048[] __asm__("s_0952d048");
extern const char name_0952d050[] __asm__("s_0952d050");

void CSGTelDevSMSApi::HandleResp_Send(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Send);
    trace.info(msg_Send, gcf);
    int v0 = 0;
    CArg_084a19f8 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_0952ce3c, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0952ce00, &a0))
            gcf = 1;
    }
    Resp_Send(v0, a0.value(), gcf, x);
}

void CSGTelDevSMSApi::HandleResp_WriteSCA(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_WriteSCA);
    trace.info(msg_WriteSCA, gcf);
    CArg_084a19f8 a0;
    if (gcf == 0) {
        if (!msg->getArg(name_0952ce00, &a0))
            gcf = 1;
    }
    Resp_WriteSCA(a0.value(), gcf, x);
}

void CSGTelDevSMSApi::HandleResp_GetMemState(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetMemState);
    trace.info(msg_GetMemState, gcf);
    CArg_084a20b0 a0;
    CArg_084a19f8 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_0952cfd0, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0952ce00, &a1))
            gcf = 1;
    }
    Resp_GetMemState(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevSMSApi::HandleEvnt_SmsReceived(CBSSArgs *msg)
{
    CHBTrace trace(&trace_SmsReceived);
    trace.info(msg_SmsReceived);
    int gcf = 0;
    int v0 = 0;
    CArg_084a22f8 a0;
    int ok0 = 0;
    if (msg->getInt(name_0952d048, &v0))
        ok0 = 1;
    int good0 = ok0 != 0;
    if (!good0 || !msg->getArg(name_0952d050, &a0))
        gcf = 1;
    Resp_SmsReceived(v0, a0.value(), gcf);
}
