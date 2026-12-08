/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace898fb94 __asm__("d_09d06e10");
extern const char m898fb94[] __asm__("s_09700d44");
void ctor087370b8(char *o) __asm__("FUN_087370b8");
void dtor08737078(char *o) __asm__("FUN_08737078");
int test089838ac(char *o) __asm__("FUN_089838ac");
void add08983a84(char *o, int b, int c) __asm__("FUN_08983a84");
int find0898fa7c(void *o, int b, int c) __asm__("FUN_0898fa7c");
void put0921c050(void *o, int *a, int *b) __asm__("FUN_0921c050");

void req0898fb94(char *self, int unused, int b, int c) __asm__("FUN_0898fb94");
void req0898fb94(char *self, int unused, int b, int c)
{
    CHBTrace t(&trace898fb94);
    char L[88];
    int l1, l2;
    ctor087370b8(L);
    int v = test089838ac(*(char **)(self + 44) + 0x25c);
    if (v) {
        add08983a84(*(char **)(self + 44) + 0x25c, b, c);
        t.info(m898fb94);
    } else {
        void *o = *(void **)(*(char **)(self + 44) + 0x5d0);
        l1 = v;
        l2 = find0898fa7c(self, b, c);
        put0921c050(o, &l1, &l2);
    }
    dtor08737078(L);
}

extern const CHBTraceInfo trace898fd28 __asm__("d_09d06cf0");
extern const char m898fd28[] __asm__("s_09700ec0");
int conv0898fc60(char *self, int *a) __asm__("FUN_0898fc60");
void add08983a54(char *o, int a) __asm__("FUN_08983a54");

void req0898fd28(char *self, int a) __asm__("FUN_0898fd28");
void req0898fd28(char *self, int a)
{
    CHBTrace t(&trace898fd28);
    char L[88];
    int q1, l2, q3;
    int c = a;
    t.info(m898fd28, c);
    ctor087370b8(L);
    char *o = *(char **)(self + 44);
    char *vt = *(char **)o + 0xbc;
    q1 = conv0898fc60(self, &a);
    ((void (*)(char *, int *, char *))*(int *)(vt + 32))(o, &q1, L);
    int v = test089838ac(*(char **)(self + 44) + 0x25c);
    if (v) {
        add08983a54(*(char **)(self + 44) + 0x25c, c);
    } else {
        void *h = *(void **)(*(char **)(self + 44) + 0x5d0);
        l2 = v;
        q3 = conv0898fc60(self, &a);
        put0921c050(h, &l2, &q3);
    }
    dtor08737078(L);
}
