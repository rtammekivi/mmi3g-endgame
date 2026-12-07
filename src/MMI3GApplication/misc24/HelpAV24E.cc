/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0842aae8 __asm__("d_09cdbecc");
extern const unsigned char cnt0842aae8 __asm__("d_095d00a0");
extern char tab0842aae8[] __asm__("d_095d0070");
char *new0842aae8(int) __asm__("FUN_0807e738");
void init0842aae8(char *, int, char *) __asm__("FUN_08434f2c");
void ap0842aae8(char *, char **) __asm__("FUN_0805f580");
void g0842aae8(char *) __asm__("FUN_0842a924");
void f0842aae8(char *self) __asm__("FUN_0842aae8");

void f0842aae8(char *self)
{
    CHBTrace t(&ti0842aae8);
    for (unsigned char i = 0; i < cnt0842aae8; i++) {
        char *l = self + 68;
        char *p = new0842aae8(48);
        if (p)
            init0842aae8(p, *(int *)(self + 24), tab0842aae8 + i * 3);
        char *q = p;
        ap0842aae8(l, &q);
    }
    g0842aae8(self);
}
struct T0842aa1c {
    char a, b, c;
};
extern const CHBTraceInfo ti0842aa1c __asm__("d_09cdbecc");
T0842aa1c *at0842aa1c(char *, int) __asm__("FUN_0842a0bc");
char *new0842aa1c(int) __asm__("FUN_0807e738");
void init0842aa1c(char *, int, T0842aa1c *) __asm__("FUN_08434f2c");
void ap0842aa1c(char *, char **) __asm__("FUN_0805f580");
void g0842aa1c(char *) __asm__("FUN_0842a924");
void f0842aa1c(char *self, char *src) __asm__("FUN_0842aa1c");

void f0842aa1c(char *self, char *src)
{
    CHBTrace t(&ti0842aa1c);
    for (unsigned char i = 0; i < *(int *)src; i++) {
        T0842aa1c e;
        e.a = at0842aa1c(src, i)->a;
        e.b = at0842aa1c(src, i)->b;
        e.c = at0842aa1c(src, i)->c;
        char *l = self + 68;
        char *p = new0842aa1c(48);
        if (p)
            init0842aa1c(p, *(int *)(self + 24), &e);
        char *q = p;
        ap0842aa1c(l, &q);
    }
    g0842aa1c(self);
}
