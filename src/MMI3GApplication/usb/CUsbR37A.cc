/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i089c68c8 __asm__("d_09d08c64");
int c089c68c8(int) __asm__("FUN_090046b0");
int d089c68c8(int, unsigned char) __asm__("FUN_089c643c");
int e089c68c8(int) __asm__("FUN_09003fe4");
int f089c68c8(int, unsigned char) __asm__("FUN_089c6488");
int g089c68c8(int) __asm__("FUN_08c6d43a");
typedef void (*Fn)(char *, int *);

#define EMITB(L) { \
        char *o = self + 20; \
        int *q = (int *)(o + 108); \
        int tv = *q; \
        char *vt = *(char **)(self + 20); \
        v = tv; \
        int L = 0; \
        (*(Fn *)(vt + 16))(o, &L); \
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v); }

#define EMIT(L) { \
        char *o = self + 20; \
        int *q = (int *)(o + 108); \
        v = *q; \
        int L = 0; \
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &L); \
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v); }

void h089c68c8(char *self, int *a) __asm__("FUN_089c68c8");
void h089c68c8(char *self, int *a)
{
    CHBTrace t(&i089c68c8);
    char *c = self + 0xbc;
    int r = c089c68c8(*(int *)(c + 8));
    int v = 0;
    int ok = *(short *)(*(char **)(c + 8) + 6) != 0x7fff;
    int w = 0;
    if (ok != 1)
        EMIT(l4)
    else if (d089c68c8(r, 1) != 1)
        EMIT(l12)
    else if (e089c68c8(r) != 1)
        EMIT(l16)
    else {
        switch (*a) {
        case 0:
            w = f089c68c8(r, 1);
            break;
        case 1:
            w = f089c68c8(r, 0);
            break;
        }
        if (w != 1)
            EMITB(l20)
        else if (g089c68c8(r) != 1)
            EMITB(l24)
    }
}
