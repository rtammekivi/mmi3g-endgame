/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
struct T0886b4ac {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); 
    virtual void call(const int *);
};
struct H0886b4ac { char pad[312]; T0886b4ac *a; T0886b4ac *b; };
extern const CHBTraceInfo i0886b4ac __asm__("d_09cfec64");
extern const char s0886b4ac[] __asm__("s_09677c60");
void f0886b4ac(H0886b4ac *h, const int *x) __asm__("FUN_0886b4ac");
void f0886b4ac(H0886b4ac *h, const int *x)
{
    CHBTrace trace(&i0886b4ac);
    trace.info(s0886b4ac, *x);
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b520 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); 
    virtual void call(const int *);
};
struct H0886b520 { char pad[312]; T0886b520 *a; T0886b520 *b; };
extern const CHBTraceInfo i0886b520 __asm__("d_09cfec58");
extern const char s0886b520[] __asm__("s_09677c8c");
void f0886b520(H0886b520 *h, const int *x) __asm__("FUN_0886b520");
void f0886b520(H0886b520 *h, const int *x)
{
    CHBTrace trace(&i0886b520);
    trace.info(s0886b520, *x);
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b594 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); 
    virtual void call(const int *);
};
struct H0886b594 { char pad[312]; T0886b594 *a; T0886b594 *b; };
extern const CHBTraceInfo i0886b594 __asm__("d_09cfec4c");
extern const char s0886b594[] __asm__("s_09677cb8");
void f0886b594(H0886b594 *h, const int *x) __asm__("FUN_0886b594");
void f0886b594(H0886b594 *h, const int *x)
{
    CHBTrace trace(&i0886b594);
    trace.info(s0886b594, *x);
    h->a->call(x);
    h->b->call(x);
}

#include "CHBTrace.h"
struct T0886b608 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); 
    virtual void call(const int *);
};
struct H0886b608 { char pad[312]; T0886b608 *a; T0886b608 *b; };
extern const CHBTraceInfo i0886b608 __asm__("d_09cfec40");
extern const char s0886b608[] __asm__("s_09677ce0");
void f0886b608(H0886b608 *h, const int *x) __asm__("FUN_0886b608");
void f0886b608(H0886b608 *h, const int *x)
{
    CHBTrace trace(&i0886b608);
    trace.info(s0886b608, *x);
    h->a->call(x);
    h->b->call(x);
}
