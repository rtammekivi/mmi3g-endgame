/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceInfo9cfc2d8 __asm__("d_09cfc2d8");
extern const CHBTraceInfo traceInfo9cfc350 __asm__("d_09cfc350");
extern const CHBTraceInfo traceInfo9cfc374 __asm__("d_09cfc374");
extern const CHBTraceInfo traceInfo9cfc38c __asm__("d_09cfc38c");
extern const CHBTraceInfo traceInfo9cfc3b0 __asm__("d_09cfc3b0");
extern const CHBTraceInfo traceInfo9cfc554 __asm__("d_09cfc554");
extern const CHBTraceInfo traceInfo9cfc5b4 __asm__("d_09cfc5b4");
extern const CHBTraceInfo traceInfo9cfc5fc __asm__("d_09cfc5fc");
extern const CHBTraceInfo traceInfo9cfc62c __asm__("d_09cfc62c");
extern const char text9652cc0[] __asm__("s_09652cc0");
extern const char text9652ce0[] __asm__("s_09652ce0");
extern const char text9652d2c[] __asm__("s_09652d2c");
extern const char text9652e50[] __asm__("s_09652e50");
extern const char text9652eb8[] __asm__("s_09652eb8");
extern const char text9653b9c[] __asm__("s_09653b9c");
extern const char text9653bf4[] __asm__("s_09653bf4");
extern const char text9653c30[] __asm__("s_09653c30");
extern const char text9653d60[] __asm__("s_09653d60");
extern const char text9654380[] __asm__("s_09654380");
int getValue(void *p) __asm__("FUN_0881f348");
void call1c8c680(void *o, const CHBString &a) __asm__("FUN_0881c680");
void call1c8c7cc(void *o, const int &a) __asm__("FUN_0881c7cc");
void call1c8d51c(void *o, const int &a) __asm__("FUN_0881d51c");
void call1c8d8a4(void *o, const int &a) __asm__("FUN_0881d8a4");
void call11ff0(void *o, int a) __asm__("FUN_08811ff0");
void call127bc(void *o) __asm__("FUN_088127bc");
int test3b4(void *o, int a) __asm__("FUN_08822510");
struct BrowserArg4 { int m_0; int m_4; };

class CBrowserPresCtrl {
public:
    void f088161c0(const CHBString &a) __asm__("FUN_088161c0");
    void f088162b8(const int &a) __asm__("FUN_088162b8");
    void f08816570() __asm__("FUN_08816570");
    void f08816050(const int &a) __asm__("FUN_08816050");
    void f088137c0(const int &a) __asm__("FUN_088137c0");
    void f088175b4(const BrowserArg4 &a) __asm__("FUN_088175b4");
    void f08813194() __asm__("FUN_08813194");
    void f08813488() __asm__("FUN_08813488");
    void f08813c94(const int &a) __asm__("FUN_08813c94");
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8(int a) = 0;

private:
    char m_pad4[452];
    char m_1c8[1];
    char m_pad1c9[491];
    char m_3b4[1];
    char m_pad3b5[131];
    char m_438[1];
    char m_pad439[171];
    int m_4e4;
};

void CBrowserPresCtrl::f088161c0(const CHBString &a)
{
        CHBTrace trace(&traceInfo9cfc38c);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9653bf4, value, a.c_str());
    }
    call1c8c680(m_1c8, a);
}

void CBrowserPresCtrl::f088162b8(const int &a)
{
        CHBTrace trace(&traceInfo9cfc374);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9653c30, value, a);
    }
    call1c8c7cc(m_1c8, a);
}

void CBrowserPresCtrl::f08816570()
{
        CHBTrace trace(&traceInfo9cfc350);
    if (trace.isEnabled(64))
        trace.debug(text9653d60, getValue(m_438));
    call1c8d51c(m_1c8, m_4e4);
}

void CBrowserPresCtrl::f08816050(const int &a)
{
        CHBTrace trace(&traceInfo9cfc3b0);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9653b9c, value, a);
    }
    call1c8d8a4(m_1c8, a);
}

void CBrowserPresCtrl::f088137c0(const int &a)
{
        CHBTrace trace(&traceInfo9cfc5b4);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9652e50, value, a);
    }
    call11ff0(this, a);
}

void CBrowserPresCtrl::f088175b4(const BrowserArg4 &a)
{
        CHBTrace trace(&traceInfo9cfc2d8);
    if (trace.isEnabled(64)) {
        int value = getValue(m_438);
        trace.debug(text9654380, value, a.m_4);
    }
}

void CBrowserPresCtrl::f08813194()
{
        CHBTrace trace(&traceInfo9cfc62c);
    if (trace.isEnabled(64))
        trace.debug(text9652cc0, getValue(m_438));
    trace.error(text9652ce0);
}

void CBrowserPresCtrl::f08813488()
{
        CHBTrace trace(&traceInfo9cfc5fc);
    if (trace.isEnabled(64))
        trace.debug(text9652d2c, getValue(m_438));
    call127bc(this);
}

void CBrowserPresCtrl::f08813c94(const int &a)
{
        CHBTrace trace(&traceInfo9cfc554);
    if (trace.isEnabled(64))
        trace.debug(text9652eb8, getValue(m_438));
    if (test3b4(m_3b4, a))
        vf8(a);
}
