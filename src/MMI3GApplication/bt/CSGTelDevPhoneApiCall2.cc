/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDevMessageC1EP17CSGTelDevPhoneApi13CBSSMessageId=0x084b0b0c _ZN13CArg_084b2924C1ERKi=0x084b2924 _ZN13CArg_084b2924D1Ev=0x084adab0 _ZN13CArg_084b2fb8C1ERKi=0x084b2fb8 _ZN13CArg_084b2fb8D1Ev=0x084adc84 _ZN13CArg_084b27b0C1ERKi=0x084b27b0 _ZN13CArg_084b27b0D1Ev=0x084af060 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

class CArg_084b2924 {
public:
    CArg_084b2924(const int &v);
    ~CArg_084b2924();

private:
    int m_0[3];
};

class CArg_084b27b0 {
public:
    CArg_084b27b0(const int &v);
    ~CArg_084b27b0();

private:
    int m_0[3];
};

extern const CHBTraceInfo traceSetMuteState __asm__("d_09cddfe0");
extern const char msgSetMuteState[] __asm__("s_095340dc");
extern const CBSSMessageId idSetMuteState __asm__("d_09534104");
extern const char nameSetMuteState[] __asm__("s_0953410c");
extern const char argSetMuteState[] __asm__("s_09532954");
extern const CHBTraceInfo traceSetHandsfree __asm__("d_09cdddd0");
extern const char msgSetHandsfree[] __asm__("s_0953409c");
extern const CBSSMessageId idSetHandsfree __asm__("d_095340c4");
extern const char nameSetHandsfree[] __asm__("s_095340cc");
extern const char argSetHandsfree[] __asm__("s_09532500");

int CSGTelDevPhoneApi::CallSetMuteState(const int &a, int b)
{
    CHBTrace trace(&traceSetMuteState);
    trace.info(msgSetMuteState);
    CTelDevMessage msg(this, idSetMuteState);
    CBSSHandle *handle = lookup(nameSetMuteState);
    if (handle != 0) {
        CArg_084b2924 arg(a);
        if (handle->checkObj(argSetMuteState, &arg) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::CallSetHandsfree(const int &a, int b)
{
    CHBTrace trace(&traceSetHandsfree);
    trace.info(msgSetHandsfree);
    CTelDevMessage msg(this, idSetHandsfree);
    CBSSHandle *handle = lookup(nameSetHandsfree);
    if (handle != 0) {
        CArg_084b27b0 arg(a);
        if (handle->checkObj(argSetHandsfree, &arg) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}

class CArg_084b2fb8 {
public:
    CArg_084b2fb8(const int &v);
    ~CArg_084b2fb8();

private:
    int m_0[3];
};

extern const CHBTraceInfo traceSetDriverMode __asm__("d_09cddfc8");
extern const char msgSetDriverMode[] __asm__("s_095341a4");
extern const CBSSMessageId idSetDriverMode __asm__("d_095341cc");
extern const char nameSetDriverMode[] __asm__("s_095341d4");
extern const char argSetDriverMode[] __asm__("s_09532500");

int CSGTelDevPhoneApi::CallSetDriverMode(const int &a, int b)
{
    CHBTrace trace(&traceSetDriverMode);
    trace.info(msgSetDriverMode);
    CTelDevMessage msg(this, idSetDriverMode);
    CBSSHandle *handle = lookup(nameSetDriverMode);
    if (handle != 0) {
        CArg_084b2fb8 arg(a);
        if (handle->checkObj(argSetDriverMode, &arg) == 0) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, b, &msg);
}
