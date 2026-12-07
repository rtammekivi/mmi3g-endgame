/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct S0842647c {
    int a;
    unsigned char b;
    int c;
};
extern const CHBTraceInfo ti0842647c __asm__("d_09cdb930");
extern const char fmt0842647c[] __asm__("s_0950fcb8");
void f0842647c(char *self, S0842647c *a) __asm__("FUN_0842647c");

void f0842647c(char *self, S0842647c *a)
{
    CHBTrace t(&ti0842647c);
    t.info(fmt0842647c, a->a, a->b, a->c);
    char *p = *(char **)(self + 648);
    if (p)
        (*(void (**)(char *, S0842647c *))(*(char **)p + 16))(p, a);
    else {
        char *q = p;
        (*(void (**)(char *, char **))(*(char **)self + 268))(self, &q);
    }
}

struct S08426500 {
    int a;
    unsigned char b;
    char c;
};
extern const char fmt08426500[] __asm__("s_0950fcfc");
void f08426500(char *self, S08426500 *a) __asm__("FUN_08426500");

void f08426500(char *self, S08426500 *a)
{
    CHBTrace t(&ti0842647c);
    t.info(fmt08426500, a->a, a->b, a->c);
    char *p = *(char **)(self + 648);
    if (p)
        (*(void (**)(char *, S08426500 *))(*(char **)p + 20))(p, a);
    else {
        char *q = p;
        (*(void (**)(char *, char **))(*(char **)self + 276))(self, &q);
    }
}
