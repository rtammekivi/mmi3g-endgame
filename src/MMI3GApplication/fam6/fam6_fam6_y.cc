/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
struct T0886b3b4 {
    virtual void p0(); virtual void p1(); virtual void p2(); 
    virtual void call(const int *);
};
struct H0886b3b4 { char pad[312]; T0886b3b4 *a; T0886b3b4 *b; };
extern const CHBTraceInfo i0886b3b4 __asm__("d_09cfec7c");
extern const char s0886b3b4[] __asm__("s_09677c14");
int g0886b3b4(int) __asm__("FUN_08872164");
void f0886b3b4(H0886b3b4 *h, const int *x) __asm__("FUN_0886b3b4");
void f0886b3b4(H0886b3b4 *h, const int *x)
{
    CHBTrace trace(&i0886b3b4);
    trace.info(s0886b3b4, g0886b3b4(*x));
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b430 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); 
    virtual void call(const int *);
};
struct H0886b430 { char pad[312]; T0886b430 *a; T0886b430 *b; };
extern const CHBTraceInfo i0886b430 __asm__("d_09cfec70");
extern const char s0886b430[] __asm__("s_09677c40");
int g0886b430(int) __asm__("FUN_0887220c");
void f0886b430(H0886b430 *h, const int *x) __asm__("FUN_0886b430");
void f0886b430(H0886b430 *h, const int *x)
{
    CHBTrace trace(&i0886b430);
    trace.info(s0886b430, g0886b430(*x));
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b67c {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); 
    virtual void call(const int *);
};
struct H0886b67c { char pad[312]; T0886b67c *a; T0886b67c *b; };
extern const CHBTraceInfo i0886b67c __asm__("d_09cfec28");
extern const char s0886b67c[] __asm__("s_09677d08");
int g0886b67c(int) __asm__("FUN_088721e0");
void f0886b67c(H0886b67c *h, const int *x) __asm__("FUN_0886b67c");
void f0886b67c(H0886b67c *h, const int *x)
{
    CHBTrace trace(&i0886b67c);
    trace.info(s0886b67c, g0886b67c(*x));
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b6f8 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); 
    virtual void call(const int *);
};
struct H0886b6f8 { char pad[312]; T0886b6f8 *a; T0886b6f8 *b; };
extern const CHBTraceInfo i0886b6f8 __asm__("d_09cfebf8");
extern const char s0886b6f8[] __asm__("s_09677d2c");
int g0886b6f8(int) __asm__("FUN_08872114");
void f0886b6f8(H0886b6f8 *h, const int *x) __asm__("FUN_0886b6f8");
void f0886b6f8(H0886b6f8 *h, const int *x)
{
    CHBTrace trace(&i0886b6f8);
    trace.info(s0886b6f8, g0886b6f8(*x));
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b774 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); 
    virtual void call(const int *);
};
struct H0886b774 { char pad[312]; T0886b774 *a; T0886b774 *b; };
extern const CHBTraceInfo i0886b774 __asm__("d_09cfebe0");
extern const char s0886b774[] __asm__("s_09677d44");
int g0886b774(int) __asm__("FUN_08872114");
void f0886b774(H0886b774 *h, const int *x) __asm__("FUN_0886b774");
void f0886b774(H0886b774 *h, const int *x)
{
    CHBTrace trace(&i0886b774);
    trace.info(s0886b774, g0886b774(*x));
    h->a->call(x);
    h->b->call(x);
}
