/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char msgNotDefined[] __asm__("s_0993e3b8");
extern const CHBTraceInfo trace_09d77324 __asm__("d_09d77324");
extern const CHBTraceInfo trace_09d77318 __asm__("d_09d77318");
extern const CHBTraceInfo trace_09d7730c __asm__("d_09d7730c");
extern const CHBTraceInfo trace_09d77300 __asm__("d_09d77300");
extern const CHBTraceInfo trace_09d772f4 __asm__("d_09d772f4");
extern const CHBTraceInfo trace_09d772c4 __asm__("d_09d772c4");
extern const CHBTraceInfo trace_09d772a0 __asm__("d_09d772a0");
extern const CHBTraceInfo trace_09d772ac __asm__("d_09d772ac");
extern const CHBTraceInfo trace_09d772b8 __asm__("d_09d772b8");

struct P2 {
    int a;
    int b;
};

struct P1 {
    int a;
};

class CBTTestSink {
public:
    virtual void s0(const void *p, int id);
    virtual void s1(const void *p, int id);
    virtual void s2(const P2 &p, int id);
    virtual void s3(const P2 &p, int id);
    virtual void s4(const P1 &p, int id);
    virtual void s5(const P1 &p, int id);
    virtual void s6(const P1 &p, int id);
    virtual void s7(const P1 &p, int id);
    virtual void s8(const P1 &p, int id);
    virtual void s9(const P2 &p, int id);
    virtual void s10(const P1 &p, int id);
    virtual void s11(const P1 &p, int id);
    virtual void s12(const P1 &p, int id);
};

struct CBTTestSelf {
    int m_0;
    int m_4;
    CBTTestSink *m_8;
};

void testSink1(CBTTestSelf *self) __asm__("FUN_08f8ebe8");
void testSink1(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d77324);
    trace.warning(msgNotDefined);
    self->m_8->s1(0, 89);
}

void testSink2(CBTTestSelf *self) __asm__("FUN_08f8ec38");
void testSink2(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d77318);
    trace.warning(msgNotDefined);
    P2 p = { 0, 0 };
    __asm__("" : : "m"(p));
    self->m_8->s2(p, 89);
}

void testSink3(CBTTestSelf *self) __asm__("FUN_08f8ec90");
void testSink3(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d7730c);
    trace.warning(msgNotDefined);
    P2 p = { 0, 0 };
    __asm__("" : : "m"(p));
    self->m_8->s3(p, 89);
}

void testSink4(CBTTestSelf *self) __asm__("FUN_08f8ece8");
void testSink4(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d77300);
    trace.warning(msgNotDefined);
    P1 p = { 0 };
    self->m_8->s4(p, 89);
}

void testSink5(CBTTestSelf *self) __asm__("FUN_08f8ed3c");
void testSink5(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d772f4);
    trace.warning(msgNotDefined);
    P1 p = { 11 };
    self->m_8->s5(p, 89);
}

void testSink9(CBTTestSelf *self) __asm__("FUN_08f8ef10");
void testSink9(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d772c4);
    trace.warning(msgNotDefined);
    P2 p = { 0, 0 };
    __asm__("" : : "m"(p));
    self->m_8->s9(p, 89);
}

void testSink10(CBTTestSelf *self) __asm__("FUN_08f8ef68");
void testSink10(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d772b8);
    trace.warning(msgNotDefined);
    P1 p = { 1 };
    self->m_8->s10(p, 89);
}

void testSink11(CBTTestSelf *self) __asm__("FUN_08f8efbc");
void testSink11(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d772ac);
    trace.warning(msgNotDefined);
    P1 p = { 1 };
    self->m_8->s11(p, 89);
}

void testSink12(CBTTestSelf *self) __asm__("FUN_08f8f010");
void testSink12(CBTTestSelf *self)
{
    CHBTrace trace(&trace_09d772a0);
    trace.warning(msgNotDefined);
    P1 p = { 1 };
    self->m_8->s12(p, 89);
}
