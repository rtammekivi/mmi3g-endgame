/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN4X13EC1Ev=0x0835cd10 _ZN4X13ED1Ev=0x0835cd58 */
#include "CHBString.h"
#include "CHBTrace.h"

void h089068ec(char *, long long *, int) __asm__("FUN_089068ec");
extern const CHBTraceInfo i08906a5c __asm__("d_09d0376c");
extern const char sA08906a5c[] __asm__("s_096bf4e4");
extern const char sB08906a5c[] __asm__("s_096bf008");

void f08906a5c(char *self, long long *a) __asm__("FUN_08906a5c");
void f08906a5c(char *self, long long *a)
{
    CHBTrace t(&i08906a5c);
    t.info(sA08906a5c, *a);
    if (*a == 0x500009LL) {
        h089068ec(self, a, 0);
    } else {
        CHBString s(sB08906a5c);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 44))(o, &v2, a, &s, &v1);
    }
}

void h08908bbc(char *, long long *, int) __asm__("FUN_08908bbc");
extern const CHBTraceInfo i08908d50 __asm__("d_09d038a4");
extern const char sA08908d50[] __asm__("s_096c06a8");
extern const char sB08908d50[] __asm__("s_096c06d4");

void f08908d50(char *self, long long *a) __asm__("FUN_08908d50");
void f08908d50(char *self, long long *a)
{
    CHBTrace t(&i08908d50);
    t.info(sA08908d50, *a);
    if ((unsigned long long)(*a - 0x400002LL) <= 1ULL) {
        h08908bbc(self, a, 0);
    } else {
        t.warning(sB08908d50);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1, v2, v3;
        v2 = 3;
        v3 = 0;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v2, a, &v3, &v1);
    }
}

struct X13E {
    int m[4];
    X13E();
    ~X13E();
};

void h08906b14(char *, long long *, int) __asm__("FUN_08906b14");
extern const CHBTraceInfo i08906cc4 __asm__("d_09d03784");
extern const char sA08906cc4[] __asm__("s_096bf54c");

void f08906cc4(char *self, long long *a) __asm__("FUN_08906cc4");
void f08906cc4(char *self, long long *a)
{
    CHBTrace t(&i08906cc4);
    t.info(sA08906cc4, *a);
    if ((unsigned long long)(*a - 0x500004LL) <= 4ULL) {
        h08906b14(self, a, 0);
    } else {
        X13E x;
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, X13E *, int *))(vt + 36))(o, &v2, a, &x, &v1);
    }
}

void h08908948(char *, long long *, int) __asm__("FUN_08908948");
extern const CHBTraceInfo i08908afc __asm__("d_09d0388c");
extern const char sA08908afc[] __asm__("s_096c0648");

void f08908afc(char *self, long long *a) __asm__("FUN_08908afc");
void f08908afc(char *self, long long *a)
{
    CHBTrace t(&i08908afc);
    t.info(sA08908afc, *a);
    if ((unsigned long long)(*a - 0x400004LL) <= 4ULL) {
        h08908948(self, a, 0);
    } else {
        X13E x;
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, X13E *, int *))(vt + 36))(o, &v2, a, &x, &v1);
    }
}

void h08907080(char *, long long *, int, int) __asm__("FUN_08907080");
extern const CHBTraceInfo i08907920 __asm__("d_09d037a8");
extern const char sA08907920[] __asm__("s_096bf920");
extern const char sB08907920[] __asm__("s_096bf958");
extern const char sC08907920[] __asm__("s_096bf988");

void f08907920(char *self, long long *a, int *b) __asm__("FUN_08907920");
void f08907920(char *self, long long *a, int *b)
{
    CHBTrace t(&i08907920);
    t.info(sA08907920, *a, *b);
    if ((unsigned long long)(*a - 0x500000LL) <= 1ULL) {
        t.info(sB08907920);
        h08907080(self, a, *b, 0);
    } else {
        t.info(sC08907920);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1 = 3;
        int v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, a, &v2);
    }
}

void h08908e08(char *, long long *, int) __asm__("FUN_08908e08");
extern const CHBTraceInfo i08909698 __asm__("d_09d03880");
extern const char sA08909698[] __asm__("s_096c098c");
extern const char sB08909698[] __asm__("s_096c09bc");

void f08909698(char *self, long long *a) __asm__("FUN_08909698");
void f08909698(char *self, long long *a)
{
    CHBTrace t(&i08909698);
    t.info(sA08909698, *a);
    if ((unsigned long long)(*a - 0x400000LL) <= 1ULL) {
        h08908e08(self, a, 0);
    } else {
        t.warning(sB08909698);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1 = 3;
        int v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 40))(o, &v1, a, &v2);
    }
}

extern const CHBTraceInfo i0891c9f0 __asm__("d_09d04054");
extern const char sA0891c9f0[] __asm__("s_096cc2a4");
extern const char sB0891c9f0[] __asm__("s_096cbf00");

void f0891c9f0(char *self, long long *a) __asm__("FUN_0891c9f0");
void f0891c9f0(char *self, long long *a)
{
    CHBTrace t(&i0891c9f0);
    t.info(sA0891c9f0, *a);
    X13E x;
    t.info(sB0891c9f0);
    char *o = *(char **)(self + 52);
    char *vt = *(char **)o + 64;
    int v1;
    int v2;
    v2 = 3;
    v1 = 2;
    (*(void (**)(char *, int *, long long *, X13E *, int *))(vt + 36))(o, &v2, a, &x, &v1);
}

void h0890ac98(char *, long long *, int) __asm__("FUN_0890ac98");
extern const CHBTraceInfo i0890b084 __asm__("d_09d039ac");
extern const char sA0890b084[] __asm__("s_096c20c8");
extern const char sB0890b084[] __asm__("s_096c20fc");

void f0890b084(char *self, long long *a) __asm__("FUN_0890b084");
void f0890b084(char *self, long long *a)
{
    CHBTrace t(&i0890b084);
    t.info(sA0890b084, *a);
    switch (*a) {
    case 0x300001:
    case 0x300002:
    case 0x300003:
    case 0x300004:
    case 0x300006:
    case 0x300007:
    case 0x300008:
    case 0x300009:
    case 0x30000c:
    case 0x30000d:
    case 0x30000e:
    case 0x30000f:
    case 0x300010:
    case 0x300011:
    case 0x300012:
    case 0x300013:
    case 0x300014:
    case 0x300015:
    case 0x300016:
    case 0x300017:
    case 0x300018:
    case 0x300019:
        h0890ac98(self, a, 0);
        break;
    default: {
        t.warning(sB0890b084);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1, v2, v3;
        v2 = 3;
        v3 = 0;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v2, a, &v3, &v1);
    }
    }
}

extern const CHBTraceInfo i0891e504 __asm__("d_09d041b0");
extern const char sA0891e504[] __asm__("s_096cd6f4");
extern const char sB0891e504[] __asm__("s_096cd730");

void f0891e504(char *self, long long *a) __asm__("FUN_0891e504");
void f0891e504(char *self, long long *a)
{
    CHBTrace t(&i0891e504);
    t.info(sA0891e504, *a);
    X13E x;
    t.info(sB0891e504);
    char *o = *(char **)(self + 36);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, int *))(vt + 32))(o, &v1, a, &v2);
}

void h0890aa40(char *, long long *, int) __asm__("FUN_0890aa40");
extern const CHBTraceInfo i0890abd4 __asm__("d_09d03994");
extern const char sA0890abd4[] __asm__("s_096c1a30");

void f0890abd4(char *self, long long *a) __asm__("FUN_0890abd4");
void f0890abd4(char *self, long long *a)
{
    CHBTrace t(&i0890abd4);
    t.info(sA0890abd4, *a);
    X13E x;
    switch (*a) {
    case 0x300005:
    case 0x30000b:
        h0890aa40(self, a, 0);
        break;
    default: {
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, X13E *, int *))(vt + 36))(o, &v2, a, &x, &v1);
    }
    }
}

typedef void (*Fn5)(char *, int *, long long *, void *, int *);
extern const char sK089037a4[] __asm__("s_096bd058");

extern const CHBTraceInfo i089037a4 __asm__("d_09d0355c");
extern const char sA089037a4[] __asm__("s_096bd0dc");
extern const char sB089037a4[] __asm__("s_096bd114");
extern const char sC089037a4[] __asm__("s_096bd130");
extern const char sD089037a4[] __asm__("s_096bd170");

void f089037a4(char *self, long long *a) __asm__("FUN_089037a4");
void f089037a4(char *self, long long *a)
{
    CHBTrace t(&i089037a4);
    t.info(sA089037a4, *a);
    if (*(int *)(self + 44)) {
        if (*a == 35LL) {
            t.info(sB089037a4, *(int *)(self + 48));
            char *o = *(char **)(self + 36);
            char *vt = *(char **)o + 64;
            int v1, v2;
            v2 = 3;
            v1 = 0;
            (*(Fn5 *)(vt + 28))(o, &v2, a, self + 48, &v1);
        } else {
            t.warning(sC089037a4);
            char *o = *(char **)(self + 36);
            char *vt = *(char **)o + 64;
            int v1, v2;
            v2 = 3;
            v1 = 2;
            (*(Fn5 *)(vt + 28))(o, &v2, a, (void *)sK089037a4, &v1);
        }
    } else {
        t.warning(sD089037a4);
        char *o = *(char **)(self + 36);
        char *vt = *(char **)o + 64;
        int v1, v2;
        v2 = 3;
        v1 = 6;
        (*(Fn5 *)(vt + 28))(o, &v2, a, (void *)sK089037a4, &v1);
    }
}

extern const char sK0890423c[] __asm__("s_096bda2c");
extern const CHBTraceInfo i0890423c __asm__("d_09d035ec");
extern const char sA0890423c[] __asm__("s_096bdaa4");
extern const char sB0890423c[] __asm__("s_096bdad4");
extern const char sC0890423c[] __asm__("s_096bdae4");
extern const char sD0890423c[] __asm__("s_096bdb20");

void f0890423c(char *self, long long *a) __asm__("FUN_0890423c");
void f0890423c(char *self, long long *a)
{
    CHBTrace t(&i0890423c);
    t.info(sA0890423c, *a);
    if (*(int *)(self + 44)) {
        if (*a == 36LL) {
            t.info(sB0890423c, *(int *)(self + 48));
            char *o = *(char **)(self + 36);
            char *vt = *(char **)o + 64;
            int v1, v2;
            v2 = 3;
            v1 = 0;
            (*(Fn5 *)(vt + 28))(o, &v2, a, self + 48, &v1);
        } else {
            t.warning(sC0890423c);
            char *o = *(char **)(self + 36);
            char *vt = *(char **)o + 64;
            int v1, v2;
            v2 = 3;
            v1 = 2;
            (*(Fn5 *)(vt + 28))(o, &v2, a, (void *)sK0890423c, &v1);
        }
    } else {
        t.warning(sD0890423c);
        char *o = *(char **)(self + 36);
        char *vt = *(char **)o + 64;
        int v1, v2;
        v2 = 3;
        v1 = 6;
        (*(Fn5 *)(vt + 28))(o, &v2, a, (void *)sK0890423c, &v1);
    }
}

int h08754df0(int) __asm__("FUN_08754df0");
int h08c5ae20(int, int) __asm__("FUN_08c5ae20");
extern const CHBTraceInfo i08905060 __asm__("d_09d03670");
extern const char sA08905060[] __asm__("s_096be6e0");
extern const char sB08905060[] __asm__("s_096be71c");
extern const char sC08905060[] __asm__("s_096be730");
extern const char sD08905060[] __asm__("s_096be738");
extern const char sE08905060[] __asm__("s_096be78c");

void f08905060(char *self, long long *a) __asm__("FUN_08905060");
void f08905060(char *self, long long *a)
{
    CHBTrace t(&i08905060);
    t.info(sA08905060, *a);
    if (*a == 34LL) {
        t.info(sB08905060);
        int f = *(int *)(self + 44);
        if (f) {
            t.info(sC08905060);
            h08c5ae20(h08754df0(*(int *)(self + 40)), 1);
        } else {
            t.warning(sD08905060);
            char *o = *(char **)(self + 36);
            char *vt = *(char **)o + 64;
            int v1, v2, v3;
            v2 = 3;
            v1 = 6;
            v3 = f;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v2, a, &v3, &v1);
        }
    } else {
        X13E x;
        t.info(sE08905060);
        char *o = *(char **)(self + 36);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, X13E *, int *))(vt + 36))(o, &v2, a, &x, &v1);
    }
}

void h08906d84(char *, long long *, int) __asm__("FUN_08906d84");
extern const CHBTraceInfo i08906f5c __asm__("d_09d0379c");
extern const char sA08906f5c[] __asm__("s_096bf61c");
extern const char sB08906f5c[] __asm__("s_096bf57c");
extern const char sC08906f5c[] __asm__("s_096bf590");
extern const char sD08906f5c[] __asm__("s_096bf5ac");
extern const char sE08906f5c[] __asm__("s_096bf5cc");
extern const char sF08906f5c[] __asm__("s_096bf648");

void f08906f5c(char *self, long long *a) __asm__("FUN_08906f5c");
void f08906f5c(char *self, long long *a)
{
    CHBTrace t(&i08906f5c);
    t.info(sA08906f5c, *a);
    switch (*a) {
    case 0x500000:
        t.info(sB08906f5c);
        h08906d84(self, a, 0);
        break;
    case 0x500002:
        t.info(sC08906f5c);
        h08906d84(self, a, 0);
        break;
    case 0x500003:
        t.info(sD08906f5c);
        h08906d84(self, a, 0);
        break;
    case 0x50000a:
        t.info(sE08906f5c);
        h08906d84(self, a, 0);
        break;
    default: {
        t.info(sF08906f5c);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1, v2, v3;
        v2 = 3;
        v3 = -1;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v2, a, &v3, &v1);
    }
    }
}

void h0890b14c(char *, long long *, int, int) __asm__("FUN_0890b14c");
extern const CHBTraceInfo i0890bd28 __asm__("d_09d039b8");
extern const char sA0890bd28[] __asm__("s_096c290c");
extern const char sB0890bd28[] __asm__("s_096c2944");
extern const char sC0890bd28[] __asm__("s_096c2968");
extern const char sD0890bd28[] __asm__("s_096c2988");
extern const char sE0890bd28[] __asm__("s_096c29ac");

void f0890bd28(char *self, long long *a, int *b) __asm__("FUN_0890bd28");
void f0890bd28(char *self, long long *a, int *b)
{
    CHBTrace t(&i0890bd28);
    t.info(sA0890bd28, *a, *b);
    switch (*a) {
    case 0x300008:
        t.info(sB0890bd28);
        h0890b14c(self, a, *b, 0);
        break;
    case 0x300009:
        t.info(sC0890bd28);
        h0890b14c(self, a, *b, 0);
        break;
    case 0x30000a:
        t.info(sD0890bd28);
        h0890b14c(self, a, *b, 0);
        break;
    default: {
        t.info(sE0890bd28);
        char *o = *(char **)(self + 52);
        char *vt = *(char **)o + 64;
        int v1 = 3;
        int v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, a, &v2);
    }
    }
}

extern const CHBTraceInfo i0890d680 __asm__("d_09d03afc");
extern const char sW0890d680[] __asm__("s_096c4414");
extern const char s00890d680[] __asm__("s_096c4304");
extern const char s10890d680[] __asm__("s_096c4324");
extern const char s20890d680[] __asm__("s_096c4344");
extern const char s30890d680[] __asm__("s_096c4368");
extern const char s40890d680[] __asm__("s_096c4394");
extern const char s50890d680[] __asm__("s_096c43c0");
extern const char s60890d680[] __asm__("s_096c43e4");

void f0890d680(char *self, long long *a) __asm__("FUN_0890d680");
void f0890d680(char *self, long long *a)
{
    CHBTrace t(&i0890d680);
    switch (*a) {
    case 0x100030:
        t.info(s00890d680);
        *(unsigned char *)(self + 125) |= 1;
        break;
    case 0x100031:
        t.info(s10890d680);
        *(unsigned char *)(self + 125) |= 2;
        break;
    case 0x100032:
        t.info(s20890d680);
        *(unsigned char *)(self + 125) |= 4;
        break;
    case 0x100033:
        t.info(s30890d680);
        *(unsigned char *)(self + 125) |= 8;
        break;
    case 0x100034:
        t.info(s40890d680);
        *(unsigned char *)(self + 125) |= 16;
        break;
    case 0x100035:
        t.info(s50890d680);
        *(unsigned char *)(self + 125) |= 32;
        break;
    case 0x100036:
        t.info(s60890d680);
        *(unsigned char *)(self + 125) |= 64;
        break;
    default:
        t.warning(sW0890d680, *a);
        break;
    }
}

void h089148d4(char *, char *, int) __asm__("FUN_089148d4");
void h08910d9c(char *, char *, int *, int) __asm__("FUN_08910d9c");
void h08912b78(char *, char *, int) __asm__("FUN_08912b78");
void h08912f30(char *, char *, char *, int) __asm__("FUN_08912f30");
void h089140e0(char *, char *, int) __asm__("FUN_089140e0");
void h089133e4(char *, char *, char *, int) __asm__("FUN_089133e4");
extern const CHBTraceInfo i0891533c __asm__("d_09d039f4");
extern const char sA0891533c[] __asm__("s_096c70a8");

void f0891533c(char *self) __asm__("FUN_0891533c");
void f0891533c(char *self)
{
    CHBTrace t(&i0891533c);
    char *b = self + 64;
    t.error(sA0891533c, *(int *)(b + 36));
    switch (*(int *)(b + 36)) {
    case 1:
        h089148d4(self, b, 1);
        break;
    case 2: {
        int v = *(int *)(b + 12);
        h08910d9c(self, b, &v, 1);
        break;
    }
    case 3:
        h08912b78(self, b, 1);
        break;
    case 4:
        h08912f30(self, b, self + 80, 1);
        break;
    case 5:
        h089140e0(self, b, 1);
        break;
    case 6:
        h089133e4(self, b, self + 84, 1);
        break;
    }
}

extern const CHBTraceInfo i08927b74 __asm__("d_09d04420");
extern const char sA08927b74[] __asm__("s_096d29c4");
extern const char sD08927b74[] __asm__("s_096d2c24");
extern const char s008927b74[] __asm__("s_096d2a18");
extern const char s108927b74[] __asm__("s_096d2a50");
extern const char s208927b74[] __asm__("s_096d2a98");
extern const char s308927b74[] __asm__("s_096d2ae0");
extern const char s408927b74[] __asm__("s_096d2b28");
extern const char s508927b74[] __asm__("s_096d2b70");
extern const char s608927b74[] __asm__("s_096d2ba8");
extern const char s708927b74[] __asm__("s_096d2be8");

int f08927b74(int v) __asm__("FUN_08927b74");
int f08927b74(int v)
{
    CHBTrace t(&i08927b74);
    t.info(sA08927b74, v);
    switch (v) {
    case 10:
        t.info(s008927b74);
        return 1;
    case 1:
        t.info(s108927b74);
        return 2;
    case 2:
        t.info(s208927b74);
        return 4;
    case 3:
        t.info(s308927b74);
        return 8;
    case 4:
        t.info(s408927b74);
        return 16;
    case 13:
        t.info(s508927b74);
        return 32;
    case 5:
    case 6:
        t.info(s608927b74);
        return 64;
    case 7:
        t.info(s708927b74);
        return 128;
    default:
        t.info(sD08927b74);
        return 256;
    }
}

extern const CHBTraceInfo i0892e4f4 __asm__("d_09d04600");
extern const char sA0892e4f4[] __asm__("s_096d6044");
extern const char sB0892e4f4[] __asm__("s_096d6080");

void f0892e4f4(char *self, long long *a) __asm__("FUN_0892e4f4");
void f0892e4f4(char *self, long long *a)
{
    CHBTrace t(&i0892e4f4);
    t.info(sA0892e4f4, *a);
    if (*a == 0x10000aLL) {
        char *o = *(char **)(self + 4);
        char *vt = *(char **)o + 64;
        int v1, v2;
        v1 = 1;
        v2 = 4;
        (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, a, &v2);
    } else {
        t.info(sB0892e4f4);
        char *o = *(char **)(self + 4);
        char *vt = *(char **)o + 64;
        int v1, v2;
        v1 = 1;
        v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, a, &v2);
    }
}
