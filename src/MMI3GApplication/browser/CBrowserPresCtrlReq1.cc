/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceInfo9cfc2e4 __asm__("d_09cfc2e4");
extern const CHBTraceInfo traceInfo9cfc3f8 __asm__("d_09cfc3f8");
extern const CHBTraceInfo traceInfo9cfc404 __asm__("d_09cfc404");
extern const CHBTraceInfo traceInfo9cfc410 __asm__("d_09cfc410");
extern const CHBTraceInfo traceInfo9cfc548 __asm__("d_09cfc548");
extern const CHBTraceInfo traceInfo9cfc590 __asm__("d_09cfc590");
extern const CHBTraceInfo traceInfo9cfc5cc __asm__("d_09cfc5cc");
extern const CHBTraceInfo traceInfo9cfc650 __asm__("d_09cfc650");
extern const char text9652c24[] __asm__("s_09652c24");
extern const char text9652c38[] __asm__("s_09652c38");
extern const char text9652e20[] __asm__("s_09652e20");
extern const char text9652e8c[] __asm__("s_09652e8c");
extern const char text9652ecc[] __asm__("s_09652ecc");
extern const char text9653a58[] __asm__("s_09653a58");
extern const char text9653a74[] __asm__("s_09653a74");
extern const char text9653a94[] __asm__("s_09653a94");
extern const char text9653ecc[] __asm__("s_09653ecc");
extern const char text9653eec[] __asm__("s_09653eec");
extern const char text9653f20[] __asm__("s_09653f20");
int getValue(void *p) __asm__("FUN_0881f348");
void callCC196c(void *o) __asm__("FUN_0881196c");
void callCC8d0(void *o, int a, const int &b) __asm__("FUN_088118d0");
int callCC168c(void *o, int a) __asm__("FUN_0881168c");
void callE8397c(void *o) __asm__("FUN_08f6397c");
void callE838e8(void *o, const int &a) __asm__("FUN_08f638e8");
void call1c8cc38(void *o, int a) __asm__("FUN_0881cc38");
void call1c8cdb4(void *o, int a) __asm__("FUN_0881cdb4");
void call1c84f0(void *o, int a, int b) __asm__("FUN_0881c4f0");
void call1c8d8a4(void *o, const int *a) __asm__("FUN_0881d8a4");
int test3b4(void *o, int a) __asm__("FUN_08822510");

class CBrowserPresCtrl {
public:
    void f08812f30() __asm__("FUN_08812f30");
    void f088135f0() __asm__("FUN_088135f0");
    void f08813960() __asm__("FUN_08813960");
    void f08813d30(const CHBString &a) __asm__("FUN_08813d30");
    void f08815c0c(int a) __asm__("FUN_08815c0c");
    void f08815c88(int a) __asm__("FUN_08815c88");
    void f08815d04(int a, int b) __asm__("FUN_08815d04");
    void f08816a14(const CHBString &a) __asm__("FUN_08816a14");
    void f08816aa4(const CHBString &a, const CHBString &b, const CHBString &c) __asm__("FUN_08816aa4");

private:
    char m_pad0[204];
    char m_cc[1];
    char m_padcd[27];
    char m_e8[1];
    char m_pade9[223];
    char m_1c8[1];
    char m_pad1c9[211];
    int m_29c;
    char m_pad2a0[8];
    CHBString m_2a8;
    char m_pad2ac[264];
    char m_3b4[1];
    char m_pad3b5[131];
    char m_438[1];
    char m_pad439[171];
    int m_4e4;
};

void CBrowserPresCtrl::f08812f30()
{
    CHBTrace trace(&traceInfo9cfc650);
    if (trace.isEnabled(64))
        trace.debug(text9652c24, getValue(m_438));
    m_4e4 = 0;
    trace.info(text9652c38);
    callCC196c(m_cc);
}

void CBrowserPresCtrl::f088135f0()
{
    CHBTrace trace(&traceInfo9cfc5cc);
    if (trace.isEnabled(64))
        trace.debug(text9652e20, getValue(m_438));
    callCC168c(m_cc, m_29c);
}

void CBrowserPresCtrl::f08813960()
{
    CHBTrace trace(&traceInfo9cfc590);
    if (trace.isEnabled(64))
        trace.debug(text9652e8c, getValue(m_438));
    callCC8d0(m_cc, m_29c, 1);
}

void CBrowserPresCtrl::f08813d30(const CHBString &a)
{
    CHBTrace trace(&traceInfo9cfc548);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9652ecc, value, a.c_str());
    }
    m_2a8 = a;
}

void CBrowserPresCtrl::f08815c0c(int a)
{
    CHBTrace trace(&traceInfo9cfc410);
    if (trace.isEnabled(64))
        trace.debug(text9653a58, getValue(m_438));
    call1c8cc38(m_1c8, a);
}

void CBrowserPresCtrl::f08815c88(int a)
{
    CHBTrace trace(&traceInfo9cfc404);
    if (trace.isEnabled(64))
        trace.debug(text9653a74, getValue(m_438));
    call1c8cdb4(m_1c8, a);
}

void CBrowserPresCtrl::f08815d04(int a, int b)
{
    CHBTrace trace(&traceInfo9cfc3f8);
    if (trace.isEnabled(64))
        trace.debug(text9653a94, getValue(m_438));
    call1c84f0(m_1c8, a, b);
}

void CBrowserPresCtrl::f08816a14(const CHBString &a)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9653ecc, value, a.c_str());
    }
    callE8397c(m_e8);
}

void CBrowserPresCtrl::f08816aa4(const CHBString &a, const CHBString &b, const CHBString &c)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9653eec, value, a.c_str(), b.c_str(), c.c_str());
    }
    trace.info(text9653f20);
    callE838e8(m_e8, 1);
}
