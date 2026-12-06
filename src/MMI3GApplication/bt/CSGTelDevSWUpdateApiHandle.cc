/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_084bc3c8C1Ev=0x084bc3c8 _ZN13CArg_084bc3c8D1Ev=0x084bc3f0 _ZN13CArg_084bc578C1Ev=0x084bc578 _ZN13CArg_084bc578D1Ev=0x084bc5a0 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_084bc3c8 {
public:
    CArg_084bc3c8();
    ~CArg_084bc3c8();
    int value() __asm__("FUN_084bc410");

private:
    char m_0[12];
};

class CArg_084bc578 {
public:
    CArg_084bc578();
    ~CArg_084bc578();
    int value() __asm__("FUN_084bc5c0");

private:
    char m_0[12];
};

class CSGTelDevSWUpdateApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void Resp_FinishUpdate(const int &, const int &, int, int);
    void HandleResp_FinishUpdate(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084bc5d0");
};

extern const CHBTraceInfo trace_FinishUpdate __asm__("d_09cde250");
extern const char msg_FinishUpdate[] __asm__("s_0953773c");
extern const char name_09537780[] __asm__("s_09537780");
extern const char name_095376f4[] __asm__("s_095376f4");

void CSGTelDevSWUpdateApi::HandleResp_FinishUpdate(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_FinishUpdate);
    trace.info(msg_FinishUpdate, gcf);
    CArg_084bc578 a0;
    CArg_084bc3c8 a1;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getArg(name_09537780, &a0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(name_095376f4, &a1))
            gcf = 1;
    }
    Resp_FinishUpdate(a0.value(), a1.value(), gcf, x);
}
