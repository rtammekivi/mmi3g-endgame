/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDevMessageC1EP17CSGTelDevPhoneApi13CBSSMessageId=0x084b0b0c _ZN13CArg_084b312cC1ERKi=0x084b312c _ZN13CArg_084b312cD1Ev=0x084ad86c _ZN13CArg_084b2a98C1ERKi=0x084b2a98 _ZN13CArg_084b2a98D1Ev=0x084ad450 _ZN13CArg_084b2b34C1ERKi=0x084b2b34 _ZN13CArg_084b2b34D1Ev=0x084ad6b4 _ZN13CArg_084b6184C1ERKi=0x084b6184 _ZN13CArg_084b6184D1Ev=0x084b2494 _ZN13CArg_084b2e1cC1ERKi=0x084b2e1c _ZN13CArg_084b2e1cD1Ev=0x084acb0c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

class CArg_084b312c {
public:
    CArg_084b312c(const int &v);
    ~CArg_084b312c();

private:
    int m_0[3];
};

class CArg_084b2a98 {
public:
    CArg_084b2a98(const int &v);
    ~CArg_084b2a98();

private:
    int m_0[3];
};

class CArg_084b2b34 {
public:
    CArg_084b2b34(const int &v);
    ~CArg_084b2b34();

private:
    int m_0[3];
};

class CArg_084b6184 {
public:
    CArg_084b6184(const int &v);
    ~CArg_084b6184();

private:
    int m_0[11];
};

class CArg_084b2e1c {
public:
    CArg_084b2e1c(const int &v);
    ~CArg_084b2e1c();

private:
    int m_0[3];
};

extern const CHBTraceInfo traceSS_Unlock __asm__("d_09cde028");
extern const char msgSS_Unlock[] __asm__("s_095341e4");
extern const CBSSMessageId idSS_Unlock __asm__("d_09534208");
extern const char nameSS_Unlock[] __asm__("s_09534210");
extern const char argSS_Unlock1[] __asm__("s_09534218");
extern const char argSS_Unlock2[] __asm__("s_09534228");

int CSGTelDevPhoneApi::CallSS_Unlock(const int &a, const int &b, int c)
{
    CHBTrace trace(&traceSS_Unlock);
    trace.info(msgSS_Unlock);
    CTelDevMessage msg(this, idSS_Unlock);
    CBSSHandle *handle = lookup(nameSS_Unlock);
    if (handle != 0) {
        CArg_084b312c arg1(a);
        int ok = 0;
        if (handle->checkObj(argSS_Unlock1, &arg1))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->check(argSS_Unlock2, *(const CHBString *)&b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo traceRingtoneVol __asm__("d_09cde118");
extern const char msgRingtoneVol[] __asm__("s_09533d44");
extern const CBSSMessageId idRingtoneVol __asm__("d_09533d6c");
extern const char nameRingtoneVol[] __asm__("s_09533d74");
extern const char argRingtoneVol1[] __asm__("s_09533d84");
extern const char argRingtoneVol2[] __asm__("s_09533d8c");

int CSGTelDevPhoneApi::CallSetRingtoneAndVolume(const int &a, const int &b, int c)
{
    CHBTrace trace(&traceRingtoneVol);
    trace.info(msgRingtoneVol);
    CTelDevMessage msg(this, idRingtoneVol);
    CBSSHandle *handle = lookup(nameRingtoneVol);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argRingtoneVol1, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argRingtoneVol2, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo traceSelectNet __asm__("d_09cde190");
extern const char msgSelectNet[] __asm__("s_09534154");
extern const CBSSMessageId idSelectNet __asm__("d_09534184");
extern const char nameSelectNet[] __asm__("s_0953418c");
extern const char argSelectNet1[] __asm__("s_09532500");
extern const char argSelectNet2[] __asm__("s_095324e4");

int CSGTelDevPhoneApi::CallSelectNetworkOperator(const int &a, const int &b, int c)
{
    CHBTrace trace(&traceSelectNet);
    trace.info(msgSelectNet);
    CTelDevMessage msg(this, idSelectNet);
    CBSSHandle *handle = lookup(nameSelectNet);
    if (handle != 0) {
        CArg_084b2e1c arg1(a);
        int ok = 0;
        if (handle->checkObj(argSelectNet1, &arg1))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->check(argSelectNet2, *(const CHBString *)&b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo traceCallWaiting __asm__("d_09cde0a0");
extern const char msgCallWaiting[] __asm__("s_095344fc");
extern const CBSSMessageId idCallWaiting __asm__("d_09534528");
extern const char nameCallWaiting[] __asm__("s_09534530");
extern const char argCallWaiting1[] __asm__("s_09533234");
extern const char argCallWaiting2[] __asm__("s_09533088");

int CSGTelDevPhoneApi::CallSS_CallWaiting(const int &a, const int &b, int c)
{
    CHBTrace trace(&traceCallWaiting);
    trace.info(msgCallWaiting);
    CTelDevMessage msg(this, idCallWaiting);
    CBSSHandle *handle = lookup(nameCallWaiting);
    if (handle != 0) {
        CArg_084b2a98 arg1(a);
        CArg_084b6184 arg2(b);
        int ok = 0;
        if (handle->checkObj(argCallWaiting1, &arg1))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkObjB(argCallWaiting2, &arg2))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo traceCallForward __asm__("d_09cde058");
extern const char msgCallForward[] __asm__("s_0953446c");
extern const CBSSMessageId idCallForward __asm__("d_09534498");
extern const char nameCallForward[] __asm__("s_095344a0");
extern const char argCallForward1[] __asm__("s_09533234");
extern const char argCallForward2[] __asm__("s_0953259c");
extern const char argCallForward3[] __asm__("s_09533138");
extern const char argCallForward4[] __asm__("s_095330fc");
extern const char argCallForward5[] __asm__("s_09533088");
extern const char argCallForward6[] __asm__("s_09533140");

int CSGTelDevPhoneApi::CallSS_CallForward(const int &a, const int &b, const int &c, const int &d, const int &e, const int &f, int g)
{
    CHBTrace trace(&traceCallForward);
    trace.info(msgCallForward);
    CTelDevMessage msg(this, idCallForward);
    CBSSHandle *handle = lookup(nameCallForward);
    if (handle != 0) {
        CArg_084b2a98 arg1(a);
        CArg_084b2b34 arg2(b);
        CArg_084b6184 arg3(e);
        int ok0 = 0;
        if (handle->checkObj(argCallForward1, &arg1))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->checkObj(argCallForward2, &arg2))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check(argCallForward3, *(const CHBString *)&c))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkInt(argCallForward4, d))
            ok3 = 1;
        int ok4 = 0;
        if (ok3 && handle->checkObjB(argCallForward5, &arg3))
            ok4 = 1;
        int ok5 = 0;
        if (ok4 && handle->checkInt(argCallForward6, f))
            ok5 = 1;
        if (!ok5) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, g, &msg);
}
