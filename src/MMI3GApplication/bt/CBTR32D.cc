/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char sName[] __asm__("s_09662854");
int name08825314(int o) __asm__("FUN_08825314");
int name08825140(const char *s, int a) __asm__("FUN_08825140");
void sleep08080784(int ms) __asm__("FUN_08080784");

extern const CHBTraceInfo trace883321c __asm__("d_09cfd178");
extern const char m883321ca[] __asm__("s_09661558");
extern const char m883321cb[] __asm__("s_0966158c");
int post0883226c(char *o, int v) __asm__("FUN_0883226c");

void reply0883321c(char *self, int a) __asm__("FUN_0883321c");
void reply0883321c(char *self, int a)
{
    CHBTrace t(&trace883321c);
    int l4;
    char *sub = self + 64;
    int n = name08825314(*(int *)(sub + 12));
    t.info(m883321ca, n, name08825140(sName, a));
    if (a != 0x205) {
        char *vt = *(char **)self;
        l4 = 1;
        ((void (*)(char *, int *))*(int *)(vt + 64 + 44))(self, &l4);
    } else {
        sleep08080784(1000);
        unsigned char *q = (unsigned char *)(self + 124);
        t.info(m883321cb, name08825314(*(int *)(sub + 12)), *q);
        post0883226c(self + 20, *q);
    }
}

extern const CHBTraceInfo trace8833e54 __asm__("d_09cfd124");
extern const char m8833e54a[] __asm__("s_09661950");
extern const char m8833e54b[] __asm__("s_09661980");
int post08832168(char *o, int v) __asm__("FUN_08832168");

void reply08833e54(char *self, int a) __asm__("FUN_08833e54");
void reply08833e54(char *self, int a)
{
    CHBTrace t(&trace8833e54);
    int l4;
    char *sub = self + 64;
    int n = name08825314(*(int *)(sub + 12));
    t.info(m8833e54a, n, name08825140(sName, a));
    if (a != 0x205) {
        char *vt = *(char **)self;
        l4 = 1;
        ((void (*)(char *, int *))*(int *)(vt + 36))(self, &l4);
    } else {
        sleep08080784(1000);
        int *q = (int *)(self + 124);
        t.info(m8833e54b, name08825314(*(int *)(sub + 12)), q[4]);
        post08832168(self + 20, q[4]);
    }
}
