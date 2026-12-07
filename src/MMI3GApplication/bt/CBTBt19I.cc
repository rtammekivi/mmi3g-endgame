/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDevMessageC1EP17CSGTelDevPhoneApi13CBSSMessageId=0x084b0b0c _ZN13CArg_084b2a98C1ERKi=0x084b2a98 _ZN13CArg_084b2a98D1Ev=0x084ad450 _ZN13CArg_084b2c6cC1ERKi=0x084b2c6c _ZN13CArg_084b2c6cD1Ev=0x084ad51c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

class CArg_084b2a98 {
public:
    CArg_084b2a98(const int &v);
    ~CArg_084b2a98();

private:
    int m_0[3];
};

class CArg_084b2c6c {
public:
    CArg_084b2c6c(const int &v);
    ~CArg_084b2c6c();

private:
    int m_0[3];
};

extern const CHBTraceInfo traceSS_CLIR __asm__("d_09cde088");
extern const char msgSS_CLIR[] __asm__("s_0953411c");
extern const CBSSMessageId idSS_CLIR __asm__("d_09534140");
extern const char nameSS_CLIR[] __asm__("s_09534148");
extern const char argSS_CLIR1[] __asm__("s_09533234");
extern const char argSS_CLIR2[] __asm__("s_09532500");

int CSGTelDevPhoneApi::CallSS_CLIR(const int &a, const int &b, int c)
{
    CHBTrace trace(&traceSS_CLIR);
    trace.info(msgSS_CLIR);
    CTelDevMessage msg(this, idSS_CLIR);
    CBSSHandle *handle = lookup(nameSS_CLIR);
    if (handle != 0) {
        CArg_084b2a98 arg1(a);
        CArg_084b2c6c arg2(b);
        int ok = 0;
        if (handle->checkObj(argSS_CLIR1, &arg1))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkObj(argSS_CLIR2, &arg2))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}
