/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_0849fdd8C1Ev=0x0849fdd8 _ZN13CArg_0849fdd8D1Ev=0x0849fe00 _ZN13CArg_084a00dcC1Ev=0x084a00dc _ZN13CArg_084a00dcD1Ev=0x084a0104 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_0849fdd8 {
public:
    CArg_0849fdd8();
    ~CArg_0849fdd8();
    int value() __asm__("FUN_0849fe20");

private:
    char m_0[12];
};

class CArg_084a00dc {
public:
    CArg_084a00dc();
    ~CArg_084a00dc();
    int value() __asm__("FUN_084a0124");

private:
    char m_0[12];
};

class CSGTelDevVCardApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Resp_GetAvailableStorage(const int &, const int &, int, int);
    virtual void s7();
    virtual void Resp_VcardReceived(const int &, int);
    virtual void Resp_VcardImportCompleted(const int &, const int &, const int &, int);
    virtual void Resp_VcardSent(const int &, int);
    void HandleResp_GetAvailableStorage(CBSSArgs *msg, int gcf, int x) __asm__("FUN_0849fedc");
    void HandleEvnt_VcardReceived(CBSSArgs *msg) __asm__("FUN_084a0064");
    void HandleEvnt_VcardImportCompleted(CBSSArgs *msg) __asm__("FUN_084a0134");
    void HandleEvnt_VcardSent(CBSSArgs *msg) __asm__("FUN_084a0224");
};

extern const CHBTraceInfo trace_GetAvailableStorage __asm__("d_09cddadc");
extern const char msg_GetAvailableStorage[] __asm__("s_0952c280");
extern const char name_0952c2c8[] __asm__("s_0952c2c8");
extern const char name_0952c278[] __asm__("s_0952c278");
extern const CHBTraceInfo trace_VcardReceived __asm__("d_09cddab8");
extern const char msg_VcardReceived[] __asm__("s_0952c30c");
extern const char name_0952c33c[] __asm__("s_0952c33c");
extern const CHBTraceInfo trace_VcardImportCompleted __asm__("d_09cddaac");
extern const char msg_VcardImportCompleted[] __asm__("s_0952c344");
extern const char name_0952c37c[] __asm__("s_0952c37c");
extern const char name_0952c384[] __asm__("s_0952c384");
extern const char name_0952c390[] __asm__("s_0952c390");
extern const CHBTraceInfo trace_VcardSent __asm__("d_09cddaa0");
extern const char msg_VcardSent[] __asm__("s_0952c3a0");

void CSGTelDevVCardApi::HandleResp_GetAvailableStorage(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetAvailableStorage);
    trace.info(msg_GetAvailableStorage, gcf);
    int v0 = 0;
    CArg_0849fdd8 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getInt(name_0952c2c8, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_0952c278, &a0))
            gcf = 1;
    }
    Resp_GetAvailableStorage(v0, a0.value(), gcf, x);
}

void CSGTelDevVCardApi::HandleEvnt_VcardReceived(CBSSArgs *msg)
{
    CHBTrace trace(&trace_VcardReceived);
    trace.info(msg_VcardReceived);
    int gcf = 0;
    int v0 = 0;
    if (!msg->getInt(name_0952c33c, &v0))
        gcf = 1;
    Resp_VcardReceived(v0, gcf);
}

void CSGTelDevVCardApi::HandleEvnt_VcardImportCompleted(CBSSArgs *msg)
{
    CHBTrace trace(&trace_VcardImportCompleted);
    trace.info(msg_VcardImportCompleted);
    int gcf = 0;
    CArg_084a00dc a0;
    int v0 = 0;
    int v1 = 0;
    int ok0 = 0;
    if (msg->getArg(name_0952c37c, &a0))
        ok0 = 1;
    int ok1 = 0;
    if (ok0 && msg->getInt(name_0952c384, &v0))
        ok1 = 1;
    int good1 = ok1 != 0;
    if (!good1 || !msg->getInt(name_0952c390, &v1))
        gcf = 1;
    Resp_VcardImportCompleted(a0.value(), v0, v1, gcf);
}

void CSGTelDevVCardApi::HandleEvnt_VcardSent(CBSSArgs *msg)
{
    CHBTrace trace(&trace_VcardSent);
    trace.info(msg_VcardSent);
    int gcf = 0;
    int v0 = 0;
    if (!msg->getInt(name_0952c33c, &v0))
        gcf = 1;
    Resp_VcardSent(v0, gcf);
}
