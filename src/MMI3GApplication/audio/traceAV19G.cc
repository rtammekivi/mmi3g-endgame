/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo tiB __asm__("d_09cdbf90");
extern const char m08432e44[] __asm__("s_09516080");
void g08066ae0(char *, unsigned char *) __asm__("FUN_08066ae0");
int f08431130(char *self, int n) __asm__("FUN_08431130");
int f08432e44(char *self, unsigned char c) __asm__("FUN_08432e44");

int f08431130(char *self, int n)
{
    CHBTrace t(&tiB);
    int r = 0;
    int b = 1 << n;
    int m = *(int *)(self + 48);
    if (b & m)
        r = 1;
    return r;
}

int f08432e44(char *self, unsigned char c)
{
    CHBTrace t(&tiB);
    char *l = self + 24;
    t.info(m08432e44, c, *(int *)(self + 24));
    g08066ae0(l, &c);
    return 1;
}
