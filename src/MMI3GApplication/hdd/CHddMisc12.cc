/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

int chk0853(char *self, int x) __asm__("FUN_0806ee98");
void other0853(char *self, int a, int b, int c) __asm__("FUN_0806f254");

void h08537540(char *self, int *p) __asm__("FUN_0853754c");
int f0853759c(char *self, int *p, int x, int y) __asm__("FUN_0853759c");
int f0853759c(char *self, int *p, int x, int y)
{
    int ret = 0;
    if (chk0853(self, x)) {
        p[1] = y;
        h08537540(self, p);
    } else {
        other0853(self, (int)p, y, x);
        ret = 1;
    }
    return ret;
}

void h0853a590(char *self, int *p) __asm__("FUN_0853a590");
int f0853a5e4(char *self, int *p, int x, int y) __asm__("FUN_0853a5e4");
int f0853a5e4(char *self, int *p, int x, int y)
{
    int ret = 0;
    if (chk0853(self, x)) {
        p[1] = y;
        h0853a590(self, p);
    } else {
        other0853(self, (int)p, y, x);
        ret = 1;
    }
    return ret;
}

int g08539738(char *) __asm__("FUN_08539738");
int g085395a8(char *, int) __asm__("FUN_085395a8");
void g0853b98c(char *, int) __asm__("FUN_0853b98c");
void f0853bd18(char *self, int a) __asm__("FUN_0853bd18");
void f0853bd18(char *self, int a)
{
    if (*(int *)(self + 0x1d4) != 2 || !g08539738(self + 0x84)) {
        g085395a8(self + 0x84, a);
        g0853b98c(self, 0xc0000004);
    }
}
