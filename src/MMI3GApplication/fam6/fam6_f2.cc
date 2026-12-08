/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
struct T088fd2f4 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19(); virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23(); virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27(); 
    virtual void call(const int &a, const unsigned long long *k, const int &b);
};
struct H088fd2f4 { char pad[20]; T088fd2f4 *t; };
extern const CHBTraceInfo i088fd2f4 __asm__("d_09d03164");
extern const char s088fd2f4a[] __asm__("s_096b9848");
extern const char s088fd2f4b[] __asm__("s_096b9874");
void f088fd2f4(H088fd2f4 *h, const unsigned long long &key) __asm__("FUN_088fd2f4");
void f088fd2f4(H088fd2f4 *h, const unsigned long long &key)
{
    CHBTrace trace(&i088fd2f4);
    trace.info(s088fd2f4a, key);
    trace.warning(s088fd2f4b);
    h->t->call(3, &key, 2);
}
