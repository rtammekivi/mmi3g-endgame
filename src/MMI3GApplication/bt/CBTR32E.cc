/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void ctor087370b8(char *o) __asm__("FUN_087370b8");
void dtor08737078(char *o) __asm__("FUN_08737078");
int find0898fa7c(void *o, int *a, int *b) __asm__("FUN_0898fa7c");

struct Fr32E {
    char l[88];
    int a;
    int b;
    int r1;
    int r2;
};

void sel0897dfb0(char *self, int a, int b) __asm__("FUN_0897dfb0");
void sel0897dfb0(char *self, int a, int b)
{
    char L[88];
    int pa, pb, q1, q2;
    pa = a;
    pb = b;
    if (*(int *)(self + 0xf64)) {
        *(int *)(self + 0xf64) = 0;
        char *vt = *(char **)self + 0xbc;
        char *sp = self + 0xf60;
        q1 = find0898fa7c(*(void **)(self + 0x4e4), &pa, &pb);
        ((void (*)(char *, char *, int *))*(int *)(vt + 60))(self, sp, &q1);
    } else {
        ctor087370b8(L);
        char *vt = *(char **)self + 0xbc;
        q2 = find0898fa7c(*(void **)(self + 0x4e4), &pa, &pb);
        ((void (*)(char *, int *, char *))*(int *)(vt + 32))(self, &q2, L);
        dtor08737078(L);
    }
}
