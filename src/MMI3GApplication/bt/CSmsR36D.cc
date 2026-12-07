/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897d6a4 __asm__("d_09d06224");
extern const char mA[] __asm__("s_096f4c98");
extern const char mB[] __asm__("s_096f4ce4");
extern const char mC[] __asm__("s_096f4cb4");
void send0897d6a4(char *o, int *v) __asm__("FUN_0897c640");
int put0897d6a4(char *o, int *v) __asm__("FUN_0897bb48");
void a0897d6a4(char *g) __asm__("FUN_09228ba8");
void b0897d6a4(char *g) __asm__("FUN_092274f4");
void c0897d6a4(char *g) __asm__("FUN_092267b0");
void d0897d6a4(char *g) __asm__("FUN_092278b0");

typedef void (*Vf)(char *, int *);

void f0897d6a4(char *self, int *a) __asm__("FUN_0897d6a4");
void f0897d6a4(char *self, int *a)
{
    CHBTrace t(&trace0897d6a4);
    register int k1 __asm__("r0") = 0x4f4;
    char *h = *(char **)(self + k1);
    register int k2 __asm__("r0") = 0x21c;
    int x = *(int *)(h + k2);
    if (x != 0) {
        t.info(mA, *a);
        switch (*a) {
        case 0:
        case 2: {
            char *q = self + 124;
            if (*(int *)q == 1) {
                int l4 = 2;
                send0897d6a4(self, &l4);
                int l8 = 0;
                put0897d6a4(self + 0x3fc, &l8);
            } else {
                char *g = self + 0x4bc;
                a0897d6a4(*(char **)(g + 56));
                b0897d6a4(*(char **)(g + 56));
            }
            break;
        }
        case 1:
        case 3: {
            char *q = self + 124;
            t.info(mC);
            int v = *(int *)q;
            if (v == 1) {
                int l12 = 3;
                send0897d6a4(self, &l12);
                int l16 = v;
                put0897d6a4(self + 0x3fc, &l16);
            } else {
                char *g = self + 0x4bc;
                c0897d6a4(*(char **)(g + 56));
                d0897d6a4(*(char **)(g + 56));
            }
            break;
        }
        }
    } else {
        t.info(mB, *a);
        register char *vt __asm__("r0") = *(char **)self;
        int l20 = x;
        register int k __asm__("r1") = 0x110;
        (*(Vf *)(vt + k))(self, &l20);
    }
}
