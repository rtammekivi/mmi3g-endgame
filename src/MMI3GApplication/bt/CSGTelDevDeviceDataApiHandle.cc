/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_084bdc80C1Ev=0x084bdc80 _ZN13CArg_084bdc80D1Ev=0x084bdca8 _ZN13CArg_084be008C1Ev=0x084be008 _ZN13CArg_084be008D1Ev=0x084bdfe8 _ZN13CArg_084be2a4C1Ev=0x084be2a4 _ZN13CArg_084be2a4D1Ev=0x084bde70 _ZN13CArg_084be3a4C1Ev=0x084be3a4 _ZN13CArg_084be3a4D1Ev=0x084be3cc */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_084bdc80 {
public:
    CArg_084bdc80();
    ~CArg_084bdc80();
    int value() __asm__("FUN_084bdcc8");

private:
    char m_0[12];
};

class CArg_084be008 {
public:
    CArg_084be008();
    ~CArg_084be008();
    int value() __asm__("FUN_084be030");

private:
    char m_0[12];
};

class CArg_084be2a4 {
public:
    CArg_084be2a4();
    ~CArg_084be2a4();
    int value() __asm__("FUN_084be2cc");

private:
    char m_0[12];
};

class CArg_084be3a4 {
public:
    CArg_084be3a4();
    ~CArg_084be3a4();
    int value() __asm__("FUN_084be3ec");

private:
    char m_0[12];
};

class CSGTelDevDeviceDataApi {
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
    virtual void s11();
    virtual void s12();
    virtual void Resp_Authenticate(const int &, const int &, int, int);
    virtual void s14();
    virtual void Resp_DdDownloadedEntries(const int &, int);
    virtual void Resp_DdSimuCallstackChanged(const int &, const int &, int);
    virtual void Resp_DdAuthenticationRequired(const int &, const int &, const CHBString &, int);
    void HandleResp_Authenticate(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084be040");
    void HandleEvnt_DdDownloadedEntries(CBSSArgs *msg) __asm__("FUN_084be22c");
    void HandleEvnt_DdSimuCallstackChanged(CBSSArgs *msg) __asm__("FUN_084be2dc");
    void HandleEvnt_DdAuthenticationRequired(CBSSArgs *msg) __asm__("FUN_084be3fc");
};

extern const CHBTraceInfo trace_Authenticate __asm__("d_09cde2d4");
extern const char msg_Authenticate[] __asm__("s_09538a20");
extern const char name_09538a64[] __asm__("s_09538a64");
extern const char name_0953894c[] __asm__("s_0953894c");
extern const CHBTraceInfo trace_DdDownloadedEntries __asm__("d_09cde2bc");
extern const char msg_DdDownloadedEntries[] __asm__("s_09538ab4");
extern const char name_09538af0[] __asm__("s_09538af0");
extern const CHBTraceInfo trace_DdSimuCallstackChanged __asm__("d_09cde2b0");
extern const char msg_DdSimuCallstackChanged[] __asm__("s_09538af8");
extern const char name_09538b34[] __asm__("s_09538b34");
extern const char name_09538b44[] __asm__("s_09538b44");
extern const CHBTraceInfo trace_DdAuthenticationRequired __asm__("d_09cde2a4");
extern const char msg_DdAuthenticationRequired[] __asm__("s_09538b50");
extern const char name_09538b90[] __asm__("s_09538b90");
extern const char name_09538ba0[] __asm__("s_09538ba0");

void CSGTelDevDeviceDataApi::HandleResp_Authenticate(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_Authenticate);
    trace.info(msg_Authenticate, gcf);
    CArg_084be008 a0;
    CArg_084bdc80 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09538a64, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0953894c, &a1))
            gcf = 1;
    }
    Resp_Authenticate(a0.value(), a1.value(), gcf, x);
}

void CSGTelDevDeviceDataApi::HandleEvnt_DdDownloadedEntries(CBSSArgs *msg)
{
    CHBTrace trace(&trace_DdDownloadedEntries);
    trace.info(msg_DdDownloadedEntries);
    int gcf = 0;
    int v0 = 0;
    if (!msg->getInt(name_09538af0, &v0))
        gcf = 1;
    Resp_DdDownloadedEntries(v0, gcf);
}

void CSGTelDevDeviceDataApi::HandleEvnt_DdSimuCallstackChanged(CBSSArgs *msg)
{
    CHBTrace trace(&trace_DdSimuCallstackChanged);
    trace.info(msg_DdSimuCallstackChanged);
    int gcf = 0;
    CArg_084be2a4 a0;
    int v0 = 0;
    int ok0 = 0;
    if (msg->getArg(name_09538b34, &a0))
        ok0 = 1;
    int good0 = ok0 != 0;
    if (!good0 || !msg->getInt(name_09538b44, &v0))
        gcf = 1;
    Resp_DdSimuCallstackChanged(a0.value(), v0, gcf);
}

void CSGTelDevDeviceDataApi::HandleEvnt_DdAuthenticationRequired(CBSSArgs *msg)
{
    CHBTrace trace(&trace_DdAuthenticationRequired);
    trace.info(msg_DdAuthenticationRequired);
    int gcf = 0;
    CArg_084be008 a0;
    CArg_084be3a4 a1;
    CHBString s0;
    int ok0 = 0;
    if (msg->getArg(name_09538a64, &a0))
        ok0 = 1;
    int ok1 = 0;
    if (ok0 && msg->getArg(name_09538b90, &a1))
        ok1 = 1;
    int good1 = ok1 != 0;
    if (!good1 || !msg->getString(name_09538ba0, &s0))
        gcf = 1;
    Resp_DdAuthenticationRequired(a0.value(), a1.value(), s0, gcf);
}
