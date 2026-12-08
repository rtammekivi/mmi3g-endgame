/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
struct T08875954 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); 
    virtual void call(int);
};
struct H08875954 { char pad[396]; T08875954 *t; };
extern const CHBTraceInfo i08875954 __asm__("d_09cff18c");
void f08875954(H08875954 *h, int x) __asm__("FUN_08875954");
void f08875954(H08875954 *h, int x)
{
    CHBTrace trace(&i08875954);
    h->t->call(x);
}

#include "CHBTrace.h"
struct T088759fc {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); 
    virtual void call(int);
};
struct H088759fc { char pad[396]; T088759fc *t; };
extern const CHBTraceInfo i088759fc __asm__("d_09cff174");
void f088759fc(H088759fc *h, int x) __asm__("FUN_088759fc");
void f088759fc(H088759fc *h, int x)
{
    CHBTrace trace(&i088759fc);
    h->t->call(x);
}

#include "CHBTrace.h"
struct T08875a50 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); 
    virtual void call(int);
};
struct H08875a50 { char pad[396]; T08875a50 *t; };
extern const CHBTraceInfo i08875a50 __asm__("d_09cff168");
void f08875a50(H08875a50 *h, int x) __asm__("FUN_08875a50");
void f08875a50(H08875a50 *h, int x)
{
    CHBTrace trace(&i08875a50);
    h->t->call(x);
}

#include "CHBTrace.h"
struct T08875aa4 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14(); 
    virtual void call(int);
};
struct H08875aa4 { char pad[396]; T08875aa4 *t; };
extern const CHBTraceInfo i08875aa4 __asm__("d_09cff15c");
void f08875aa4(H08875aa4 *h, int x) __asm__("FUN_08875aa4");
void f08875aa4(H08875aa4 *h, int x)
{
    CHBTrace trace(&i08875aa4);
    h->t->call(x);
}
