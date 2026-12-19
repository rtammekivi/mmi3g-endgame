/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 */
#include "CHBTrace.h"
#include "CHBString.h"
void baseCtor(char *self) __asm__("FUN_089eab48");
struct StrRecC {
    int m_0[4];
    CHBString *a;
    CHBString *b;
    CHBString *c;
    char **list;
    CHBString *d;
};
extern char vt0922ec80[] __asm__("d_099e96e8");
extern const CHBTraceInfo trace0922ec80 __asm__("d_09d83578");
extern const char info0922ec80[] __asm__("s_099e99f4");
extern const char err10922ec80[] __asm__("s_099e9a38");
extern const char err20922ec80[] __asm__("s_099e9a7c");
extern const char ext0922ec80[] __asm__("s_099e9ac8");
void f0922ec80(char *self, int b, const char *c, const char *d) __asm__("FUN_0922ec80");
void f0922ec80(char *self, int b, const char *c, const char *d)
{
    baseCtor(self);
    *(char **)self = vt0922ec80;
    StrRecC *r = (StrRecC *)(self + 124);
    r->a = 0;
    r->b = 0;
    r->c = 0;
    r->list = 0;
    r->d = 0;
    CHBTrace t(&trace0922ec80);
    t.info(info0922ec80, b, c, d);
    if (((c == 0) | (d == 0)) != 0)
        t.error(err10922ec80);
    else {
        r->a = new CHBString(c);
        r->b = new CHBString(d);
        r->c = new CHBString(c);
        if (!r->a || !r->b || !r->c)
            t.error(err20922ec80);
        else
            *r->c += ext0922ec80;
    }
}

extern char vt09230724[] __asm__("d_099ea4ec");
extern const CHBTraceInfo trace09230724 __asm__("d_09d83590");
extern const char info09230724[] __asm__("s_099ea680");
extern const char err109230724[] __asm__("s_099ea6c4");
extern const char err209230724[] __asm__("s_099ea700");
extern const char ext09230724[] __asm__("s_099ea744");
void f09230724(char *self, int b, const char *c, const char *d) __asm__("FUN_09230724");
void f09230724(char *self, int b, const char *c, const char *d)
{
    baseCtor(self);
    *(char **)self = vt09230724;
    StrRecC *r = (StrRecC *)(self + 124);
    r->a = 0;
    r->b = 0;
    r->c = 0;
    r->list = 0;
    r->d = 0;
    CHBTrace t(&trace09230724);
    t.info(info09230724, b, c, d);
    if (((c == 0) | (d == 0)) != 0)
        t.error(err109230724);
    else {
        r->a = new CHBString(c);
        r->b = new CHBString(d);
        r->c = new CHBString(c);
        if (!r->a || !r->b || !r->c)
            t.error(err209230724);
        else
            *r->c += ext09230724;
    }
}
