/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CArg_084a6af8C1Ev=0x084a6af8 _ZN13CArg_084a6af8D1Ev=0x084a6b20 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CArg_084a6af8 {
public:
    CArg_084a6af8();
    ~CArg_084a6af8();
    int value() __asm__("FUN_084a6b40");

private:
    char m_0[12];
};

class CSGTelDevVersionInfoApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Resp_GetHWVersion(const CHBString &, const CHBString &, const int &, int, int);
    void HandleResp_GetHWVersion(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084a6b50");
};

extern const CHBTraceInfo trace_GetHWVersion __asm__("d_09cddc80");
extern const char msg_GetHWVersion[] __asm__("s_0952e28c");
extern const char name_0952e2d0[] __asm__("s_0952e2d0");
extern const char name_0952e2dc[] __asm__("s_0952e2dc");
extern const char name_0952e2e8[] __asm__("s_0952e2e8");

void CSGTelDevVersionInfoApi::HandleResp_GetHWVersion(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_GetHWVersion);
    trace.info(msg_GetHWVersion, gcf);
    CHBString s0;
    CHBString s1;
    CArg_084a6af8 a0;
    if (gcf == 0) {
        int ok0 = 0;
        if (msg->getString(name_0952e2d0, &s0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && msg->getString(name_0952e2dc, &s1))
            ok1 = 1;
        int good1 = ok1 != 0;
        if (!good1 || !msg->getArg(name_0952e2e8, &a0))
            gcf = 1;
    }
    Resp_GetHWVersion(s0, s1, a0.value(), gcf, x);
}
