/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i089c677c __asm__("d_09d08c64");
int c089c677c(int) __asm__("FUN_090046d6");
int d089c677c(int) __asm__("FUN_09004590");
int e089c677c(int, unsigned char) __asm__("FUN_089c6520");
int f089c677c(int) __asm__("FUN_08c6d43a");
typedef void (*Fn)(char *, int *);

void g089c677c(char *self, unsigned char *a) __asm__("FUN_089c677c");
void g089c677c(char *self, unsigned char *a)
{
    CHBTrace t(&i089c677c);
    char *c = self + 0xbc;
    int z = 0;
    int r = c089c677c(*(int *)(c + 8));
    int v = 0;
    int ok = *(short *)(*(char **)(c + 8) + 6) != 0x7fff;
    if (ok != 1) {
        char *o = self + 20;
        int *q = (int *)(o + 108);
        v = *q;
        int l4 = z;
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &l4);
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v);
    } else if (d089c677c(r) != 1) {
        char *o = self + 20;
        int *q = (int *)(o + 108);
        v = *q;
        int l12 = z;
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &l12);
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v);
    } else if (e089c677c(r, *a) != 1) {
        char *o = self + 20;
        int *q = (int *)(o + 108);
        v = *q;
        int l16 = z;
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &l16);
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v);
    } else if (f089c677c(r) != 1) {
        char *o = self + 20;
        int *q = (int *)(o + 108);
        v = *q;
        int l20 = z;
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &l20);
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v);
    }
}
