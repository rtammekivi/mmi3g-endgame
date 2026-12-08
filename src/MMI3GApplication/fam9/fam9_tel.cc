/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CMsg_084b0b0cC1EPv13CBSSMessageId=0x084b0b0c */
#include "CHBTrace.h"
#include "CTelDevApi.h"

class CMsg_084b0b0c {
public:
    CMsg_084b0b0c(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CApi_084b0b0c {
public:
    int Call_084b0b28(int b) __asm__("FUN_084b0b28");
    int Call_084b0bb4(int b) __asm__("FUN_084b0bb4");
    int Call_084b0cfc(int b) __asm__("FUN_084b0cfc");
    int Call_084b0d88(int b) __asm__("FUN_084b0d88");
    int Call_084b0e14(int b) __asm__("FUN_084b0e14");
    int Call_084b0ea0(int b) __asm__("FUN_084b0ea0");
    int Call_084b0f2c(int b) __asm__("FUN_084b0f2c");
    int Call_084b0fb8(int b) __asm__("FUN_084b0fb8");
    int Call_084b1044(int b) __asm__("FUN_084b1044");
    int Call_084b10d0(int b) __asm__("FUN_084b10d0");
    int Call_084b115c(int b) __asm__("FUN_084b115c");
    int Call_084b12a4(int b) __asm__("FUN_084b12a4");
    int Call_084b1330(int b) __asm__("FUN_084b1330");
    int Call_084b13bc(int b) __asm__("FUN_084b13bc");
    int Call_084b15c0(int b) __asm__("FUN_084b15c0");
    int Call_084b1708(int b) __asm__("FUN_084b1708");
    int Call_084b1794(int b) __asm__("FUN_084b1794");
    int Call_084b1820(int b) __asm__("FUN_084b1820");
    int Call_084b18ac(int b) __asm__("FUN_084b18ac");
    int Call_084b1938(int b) __asm__("FUN_084b1938");
    int Call_084b1b60(int b) __asm__("FUN_084b1b60");
    int Call_084b1bec(int b) __asm__("FUN_084b1bec");
    int Call_084b1c78(int b) __asm__("FUN_084b1c78");
    int Call_084b1dc0(int b) __asm__("FUN_084b1dc0");
    int Call_084b1e4c(int b) __asm__("FUN_084b1e4c");
    int Call_084b1ed8(int b) __asm__("FUN_084b1ed8");
    int Call_084b1f64(int b) __asm__("FUN_084b1f64");
    int Call_084b1ff0(int b) __asm__("FUN_084b1ff0");
    int Call_084b207c(int b) __asm__("FUN_084b207c");
    int Call_084b2108(int b) __asm__("FUN_084b2108");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

extern const CHBTraceInfo trace_084b0b28 __asm__("d_09cddde8");
extern const char msg_084b0b28[] __asm__("s_09533680");
extern const CBSSMessageId id_084b0b28 __asm__("s_095336a8");
extern const char name_084b0b28[] __asm__("s_095336b0");
extern const CHBTraceInfo trace_084b0bb4 __asm__("d_09cdde00");
extern const char msg_084b0bb4[] __asm__("s_095336c0");
extern const CBSSMessageId id_084b0bb4 __asm__("s_095336ec");
extern const char name_084b0bb4[] __asm__("s_095336f4");
extern const CHBTraceInfo trace_084b0cfc __asm__("d_09cdde30");
extern const char msg_084b0cfc[] __asm__("s_09533744");
extern const CBSSMessageId id_084b0cfc __asm__("s_0953376c");
extern const char name_084b0cfc[] __asm__("s_09533774");
extern const CHBTraceInfo trace_084b0d88 __asm__("d_09cdde48");
extern const char msg_084b0d88[] __asm__("s_09533784");
extern const CBSSMessageId id_084b0d88 __asm__("s_095337ac");
extern const char name_084b0d88[] __asm__("s_095337b4");
extern const CHBTraceInfo trace_084b0e14 __asm__("d_09cdde60");
extern const char msg_084b0e14[] __asm__("s_095337c0");
extern const CBSSMessageId id_084b0e14 __asm__("s_095337ec");
extern const char name_084b0e14[] __asm__("s_095337f4");
extern const CHBTraceInfo trace_084b0ea0 __asm__("d_09cdde78");
extern const char msg_084b0ea0[] __asm__("s_09533804");
extern const CBSSMessageId id_084b0ea0 __asm__("s_09533828");
extern const char name_084b0ea0[] __asm__("s_09533830");
extern const CHBTraceInfo trace_084b0f2c __asm__("d_09cdde90");
extern const char msg_084b0f2c[] __asm__("s_0953383c");
extern const CBSSMessageId id_084b0f2c __asm__("d_09533860");
extern const char name_084b0f2c[] __asm__("s_09533868");
extern const CHBTraceInfo trace_084b0fb8 __asm__("d_09cddea8");
extern const char msg_084b0fb8[] __asm__("s_09533874");
extern const CBSSMessageId id_084b0fb8 __asm__("d_09533898");
extern const char name_084b0fb8[] __asm__("s_095338a0");
extern const CHBTraceInfo trace_084b1044 __asm__("d_09cddec0");
extern const char msg_084b1044[] __asm__("s_095338ac");
extern const CBSSMessageId id_084b1044 __asm__("s_095338d0");
extern const char name_084b1044[] __asm__("s_095338d8");
extern const CHBTraceInfo trace_084b10d0 __asm__("d_09cdded8");
extern const char msg_084b10d0[] __asm__("s_095338e4");
extern const CBSSMessageId id_084b10d0 __asm__("s_09533908");
extern const char name_084b10d0[] __asm__("s_09533910");
extern const CHBTraceInfo trace_084b115c __asm__("d_09cddef0");
extern const char msg_084b115c[] __asm__("s_09533918");
extern const CBSSMessageId id_084b115c __asm__("s_09533938");
extern const char name_084b115c[] __asm__("s_09533940");
extern const CHBTraceInfo trace_084b12a4 __asm__("d_09cddf20");
extern const char msg_084b12a4[] __asm__("s_0953398c");
extern const CBSSMessageId id_084b12a4 __asm__("s_095339b0");
extern const char name_084b12a4[] __asm__("s_095339b8");
extern const CHBTraceInfo trace_084b1330 __asm__("d_09cddf38");
extern const char msg_084b1330[] __asm__("s_095339c0");
extern const CBSSMessageId id_084b1330 __asm__("s_095339ec");
extern const char name_084b1330[] __asm__("s_095339f4");
extern const CHBTraceInfo trace_084b13bc __asm__("d_09cddf50");
extern const char msg_084b13bc[] __asm__("s_09533a08");
extern const CBSSMessageId id_084b13bc __asm__("d_09533a2c");
extern const char name_084b13bc[] __asm__("s_09533a34");
extern const CHBTraceInfo trace_084b15c0 __asm__("d_09cddf98");
extern const char msg_084b15c0[] __asm__("s_09533aa4");
extern const CBSSMessageId id_084b15c0 __asm__("s_09533ad4");
extern const char name_084b15c0[] __asm__("s_09533adc");
extern const CHBTraceInfo trace_084b1708 __asm__("d_09cddff8");
extern const char msg_084b1708[] __asm__("s_09533b40");
extern const CBSSMessageId id_084b1708 __asm__("s_09533b68");
extern const char name_084b1708[] __asm__("s_09533b70");
extern const CHBTraceInfo trace_084b1794 __asm__("d_09cde010");
extern const char msg_084b1794[] __asm__("s_09533b80");
extern const CBSSMessageId id_084b1794 __asm__("d_09533bac");
extern const char name_084b1794[] __asm__("s_09533bb4");
extern const CHBTraceInfo trace_084b1820 __asm__("d_09cde040");
extern const char msg_084b1820[] __asm__("s_09533bc8");
extern const CBSSMessageId id_084b1820 __asm__("s_09533bec");
extern const char name_084b1820[] __asm__("s_09533bf4");
extern const CHBTraceInfo trace_084b18ac __asm__("d_09cde0b8");
extern const char msg_084b18ac[] __asm__("s_09533c00");
extern const CBSSMessageId id_084b18ac __asm__("s_09533c30");
extern const char name_084b18ac[] __asm__("s_09533c38");
extern const CHBTraceInfo trace_084b1938 __asm__("d_09cde0e8");
extern const char msg_084b1938[] __asm__("s_09533ca8");
extern const CBSSMessageId id_084b1938 __asm__("s_09533cd0");
extern const char name_084b1938[] __asm__("s_09533cd8");
extern const CHBTraceInfo trace_084b1b60 __asm__("d_09cde130");
extern const char msg_084b1b60[] __asm__("s_09533d94");
extern const CBSSMessageId id_084b1b60 __asm__("s_09533dc8");
extern const char name_084b1b60[] __asm__("s_09533dd0");
extern const CHBTraceInfo trace_084b1bec __asm__("d_09cde148");
extern const char msg_084b1bec[] __asm__("s_09533de8");
extern const CBSSMessageId id_084b1bec __asm__("d_09533e10");
extern const char name_084b1bec[] __asm__("s_09533e18");
extern const CHBTraceInfo trace_084b1c78 __asm__("d_09cde160");
extern const char msg_084b1c78[] __asm__("s_09533e28");
extern const CBSSMessageId id_084b1c78 __asm__("s_09533e5c");
extern const char name_084b1c78[] __asm__("s_09533e64");
extern const CHBTraceInfo trace_084b1dc0 __asm__("d_09cde1a8");
extern const char msg_084b1dc0[] __asm__("s_09533ec4");
extern const CBSSMessageId id_084b1dc0 __asm__("s_09533ef0");
extern const char name_084b1dc0[] __asm__("s_09533ef8");
extern const CHBTraceInfo trace_084b1e4c __asm__("d_09cde1c0");
extern const char msg_084b1e4c[] __asm__("s_09533f08");
extern const CBSSMessageId id_084b1e4c __asm__("s_09533f38");
extern const char name_084b1e4c[] __asm__("s_09533f40");
extern const CHBTraceInfo trace_084b1ed8 __asm__("d_09cde1d8");
extern const char msg_084b1ed8[] __asm__("s_09533f54");
extern const CBSSMessageId id_084b1ed8 __asm__("d_09533f7c");
extern const char name_084b1ed8[] __asm__("s_09533f84");
extern const CHBTraceInfo trace_084b1f64 __asm__("d_09cde1f0");
extern const char msg_084b1f64[] __asm__("s_09533f94");
extern const CBSSMessageId id_084b1f64 __asm__("s_09533fbc");
extern const char name_084b1f64[] __asm__("s_09533fc4");
extern const CHBTraceInfo trace_084b1ff0 __asm__("d_09cde208");
extern const char msg_084b1ff0[] __asm__("s_09533fd4");
extern const CBSSMessageId id_084b1ff0 __asm__("s_09533ffc");
extern const char name_084b1ff0[] __asm__("s_09534004");
extern const CHBTraceInfo trace_084b207c __asm__("d_09cde220");
extern const char msg_084b207c[] __asm__("s_09534014");
extern const CBSSMessageId id_084b207c __asm__("s_09534040");
extern const char name_084b207c[] __asm__("s_09534048");
extern const CHBTraceInfo trace_084b2108 __asm__("d_09cde238");
extern const char msg_084b2108[] __asm__("s_0953405c");
extern const CBSSMessageId id_084b2108 __asm__("s_09534084");
extern const char name_084b2108[] __asm__("s_0953408c");

int CApi_084b0b0c::Call_084b0b28(int b)
{
    CHBTrace trace(&trace_084b0b28);
    trace.info(msg_084b0b28);
    CMsg_084b0b0c msg(this, id_084b0b28);
    CBSSHandleT *handle = lookup(name_084b0b28);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0bb4(int b)
{
    CHBTrace trace(&trace_084b0bb4);
    trace.info(msg_084b0bb4);
    CMsg_084b0b0c msg(this, id_084b0bb4);
    CBSSHandleT *handle = lookup(name_084b0bb4);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0cfc(int b)
{
    CHBTrace trace(&trace_084b0cfc);
    trace.info(msg_084b0cfc);
    CMsg_084b0b0c msg(this, id_084b0cfc);
    CBSSHandleT *handle = lookup(name_084b0cfc);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0d88(int b)
{
    CHBTrace trace(&trace_084b0d88);
    trace.info(msg_084b0d88);
    CMsg_084b0b0c msg(this, id_084b0d88);
    CBSSHandleT *handle = lookup(name_084b0d88);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0e14(int b)
{
    CHBTrace trace(&trace_084b0e14);
    trace.info(msg_084b0e14);
    CMsg_084b0b0c msg(this, id_084b0e14);
    CBSSHandleT *handle = lookup(name_084b0e14);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0ea0(int b)
{
    CHBTrace trace(&trace_084b0ea0);
    trace.info(msg_084b0ea0);
    CMsg_084b0b0c msg(this, id_084b0ea0);
    CBSSHandleT *handle = lookup(name_084b0ea0);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0f2c(int b)
{
    CHBTrace trace(&trace_084b0f2c);
    trace.info(msg_084b0f2c);
    CMsg_084b0b0c msg(this, id_084b0f2c);
    CBSSHandleT *handle = lookup(name_084b0f2c);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b0fb8(int b)
{
    CHBTrace trace(&trace_084b0fb8);
    trace.info(msg_084b0fb8);
    CMsg_084b0b0c msg(this, id_084b0fb8);
    CBSSHandleT *handle = lookup(name_084b0fb8);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1044(int b)
{
    CHBTrace trace(&trace_084b1044);
    trace.info(msg_084b1044);
    CMsg_084b0b0c msg(this, id_084b1044);
    CBSSHandleT *handle = lookup(name_084b1044);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b10d0(int b)
{
    CHBTrace trace(&trace_084b10d0);
    trace.info(msg_084b10d0);
    CMsg_084b0b0c msg(this, id_084b10d0);
    CBSSHandleT *handle = lookup(name_084b10d0);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b115c(int b)
{
    CHBTrace trace(&trace_084b115c);
    trace.info(msg_084b115c);
    CMsg_084b0b0c msg(this, id_084b115c);
    CBSSHandleT *handle = lookup(name_084b115c);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b12a4(int b)
{
    CHBTrace trace(&trace_084b12a4);
    trace.info(msg_084b12a4);
    CMsg_084b0b0c msg(this, id_084b12a4);
    CBSSHandleT *handle = lookup(name_084b12a4);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1330(int b)
{
    CHBTrace trace(&trace_084b1330);
    trace.info(msg_084b1330);
    CMsg_084b0b0c msg(this, id_084b1330);
    CBSSHandleT *handle = lookup(name_084b1330);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b13bc(int b)
{
    CHBTrace trace(&trace_084b13bc);
    trace.info(msg_084b13bc);
    CMsg_084b0b0c msg(this, id_084b13bc);
    CBSSHandleT *handle = lookup(name_084b13bc);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b15c0(int b)
{
    CHBTrace trace(&trace_084b15c0);
    trace.info(msg_084b15c0);
    CMsg_084b0b0c msg(this, id_084b15c0);
    CBSSHandleT *handle = lookup(name_084b15c0);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1708(int b)
{
    CHBTrace trace(&trace_084b1708);
    trace.info(msg_084b1708);
    CMsg_084b0b0c msg(this, id_084b1708);
    CBSSHandleT *handle = lookup(name_084b1708);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1794(int b)
{
    CHBTrace trace(&trace_084b1794);
    trace.info(msg_084b1794);
    CMsg_084b0b0c msg(this, id_084b1794);
    CBSSHandleT *handle = lookup(name_084b1794);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1820(int b)
{
    CHBTrace trace(&trace_084b1820);
    trace.info(msg_084b1820);
    CMsg_084b0b0c msg(this, id_084b1820);
    CBSSHandleT *handle = lookup(name_084b1820);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b18ac(int b)
{
    CHBTrace trace(&trace_084b18ac);
    trace.info(msg_084b18ac);
    CMsg_084b0b0c msg(this, id_084b18ac);
    CBSSHandleT *handle = lookup(name_084b18ac);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1938(int b)
{
    CHBTrace trace(&trace_084b1938);
    trace.info(msg_084b1938);
    CMsg_084b0b0c msg(this, id_084b1938);
    CBSSHandleT *handle = lookup(name_084b1938);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1b60(int b)
{
    CHBTrace trace(&trace_084b1b60);
    trace.info(msg_084b1b60);
    CMsg_084b0b0c msg(this, id_084b1b60);
    CBSSHandleT *handle = lookup(name_084b1b60);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1bec(int b)
{
    CHBTrace trace(&trace_084b1bec);
    trace.info(msg_084b1bec);
    CMsg_084b0b0c msg(this, id_084b1bec);
    CBSSHandleT *handle = lookup(name_084b1bec);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1c78(int b)
{
    CHBTrace trace(&trace_084b1c78);
    trace.info(msg_084b1c78);
    CMsg_084b0b0c msg(this, id_084b1c78);
    CBSSHandleT *handle = lookup(name_084b1c78);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1dc0(int b)
{
    CHBTrace trace(&trace_084b1dc0);
    trace.info(msg_084b1dc0);
    CMsg_084b0b0c msg(this, id_084b1dc0);
    CBSSHandleT *handle = lookup(name_084b1dc0);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1e4c(int b)
{
    CHBTrace trace(&trace_084b1e4c);
    trace.info(msg_084b1e4c);
    CMsg_084b0b0c msg(this, id_084b1e4c);
    CBSSHandleT *handle = lookup(name_084b1e4c);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1ed8(int b)
{
    CHBTrace trace(&trace_084b1ed8);
    trace.info(msg_084b1ed8);
    CMsg_084b0b0c msg(this, id_084b1ed8);
    CBSSHandleT *handle = lookup(name_084b1ed8);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1f64(int b)
{
    CHBTrace trace(&trace_084b1f64);
    trace.info(msg_084b1f64);
    CMsg_084b0b0c msg(this, id_084b1f64);
    CBSSHandleT *handle = lookup(name_084b1f64);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b1ff0(int b)
{
    CHBTrace trace(&trace_084b1ff0);
    trace.info(msg_084b1ff0);
    CMsg_084b0b0c msg(this, id_084b1ff0);
    CBSSHandleT *handle = lookup(name_084b1ff0);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b207c(int b)
{
    CHBTrace trace(&trace_084b207c);
    trace.info(msg_084b207c);
    CMsg_084b0b0c msg(this, id_084b207c);
    CBSSHandleT *handle = lookup(name_084b207c);
    return send(handle, b, &msg);
}

int CApi_084b0b0c::Call_084b2108(int b)
{
    CHBTrace trace(&trace_084b2108);
    trace.info(msg_084b2108);
    CMsg_084b0b0c msg(this, id_084b2108);
    CBSSHandleT *handle = lookup(name_084b2108);
    return send(handle, b, &msg);
}

