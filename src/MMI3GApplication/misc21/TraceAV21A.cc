/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct T12 {
    unsigned char a;
    unsigned char b;
    unsigned char c[10];
};
extern const CHBTraceInfo ti[] __asm__("d_09cdb948");
extern unsigned char cnt __asm__("d_095d00a8");
extern T12 tab[] __asm__("d_09cf5a5c");
extern char s1[] __asm__("d_0951065c");
extern char s2[] __asm__("d_09510570");

int f0842700c(unsigned idx, unsigned v) __asm__("FUN_0842700c");

int f0842700c(unsigned idx, unsigned v)
{
    CHBTrace t(ti);
    t.info(s2, idx, v);
    int r = 0xff;
    if ((int)(cnt > idx) & (int)(v <= 9))
        r = tab[idx].c[v];
    return r;
}

struct K {
    unsigned short a;
    unsigned short b;
};
extern const CHBTraceInfo tiB[] __asm__("d_09cdc23c");
extern char sB[] __asm__("d_095187ec");
void mk(K *, unsigned short, unsigned short) __asm__("FUN_08436d96");
void app(char *, K *) __asm__("FUN_084389f8");
void f08438a24(char *self, unsigned short *p, unsigned short *q) __asm__("FUN_08438a24");

void f08438a24(char *self, unsigned short *p, unsigned short *q)
{
    CHBTrace t(tiB);
    t.info(sB);
    K k;
    mk(&k, *q, *p);
    app(self + 0x144, &k);
    *(int *)(self + 0x154) = 0;
}
