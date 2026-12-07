/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i089c6588 __asm__("d_09d08c64");
extern const char m089c6588[] __asm__("s_0971d1bc");
int c089c6588(int) __asm__("FUN_090046c2");
int d089c6588(int) __asm__("FUN_0809d03c");
int e089c6588(int) __asm__("FUN_090042b4");
int f089c6588(int, int) __asm__("FUN_089c64c8");
int g089c6588(int) __asm__("FUN_08c6d43a");
typedef void (*Fn)(char *, int *);

#define EMIT(L) { \
        char *o = self + 20; \
        int *q = (int *)(o + 108); \
        v = *q; \
        int L = 0; \
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &L); \
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v); }

#define EMITB(L) { \
        char *o = self + 20; \
        int *q = (int *)(o + 108); \
        int tv = *q; \
        char *vt = *(char **)(self + 20); \
        v = tv; \
        int L = 0; \
        (*(Fn *)(vt + 16))(o, &L); \
        (*(Fn *)(*(char **)(self + 20) + 16))(o, &v); }

void h089c6588(char *self, int *a) __asm__("FUN_089c6588");
void h089c6588(char *self, int *a)
{
    CHBTrace t(&i089c6588);
    char *c = self + 0xbc;
    int r = c089c6588(*(int *)(c + 8));
    int k = 0;
    int v = 0;
    int ok = *(short *)(*(char **)(c + 8) + 6) != 0x7fff;
    if (ok != 1)
        EMIT(l4)
    else {
        register int sel __asm__("r6") = *a;
        __asm__("" : "+r"(sel));
        switch (sel) {
    case 0:
        k = 0;
        break;
    case 1:
        k = 1;
        break;
    case 2:
        k = 2;
        break;
    case 3:
        k = 3;
        break;
    case 4:
        k = 4;
        break;
    case 5:
        k = 5;
        break;
    case 6:
        k = 6;
        break;
    case 7:
        k = 7;
        break;
    case 8:
        k = 8;
        break;
    case 9:
        k = 9;
        break;
    case 10:
        k = 10;
        break;
    case 11:
        k = 11;
        break;
    case 12:
        k = 12;
        break;
    case 13:
        k = 13;
        break;
    case 14:
        k = 14;
        break;
    case 15:
        k = 15;
        break;
    case 16:
        k = 16;
        break;
    case 17:
        k = 17;
        break;
    case 18:
        k = 18;
        break;
    case 19:
        k = 19;
        break;
    case 20:
        k = 20;
        break;
    case 21:
        k = 21;
        break;
        default:
            t.warning(m089c6588);
            break;
        }
        if (k != d089c6588(r + 0x1b0)) {
            if (e089c6588(r) != 1)
                EMITB(l12)
            else if (f089c6588(r, k) != 1)
                EMITB(l16)
            else if (g089c6588(r) != 1)
                EMITB(l20)
        }
    }
}
