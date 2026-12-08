/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace897c6b8 __asm__("d_09d06350");
extern const char m897c6b8a[] __asm__("s_096f446c");
extern const char m897c6b8b[] __asm__("s_096f44a8");
int newId0806fb00(char *self) __asm__("FUN_0806fb00");
int put0897bd24(void *o, int *w, const int *p) __asm__("FUN_0897bd24");
void fail091b3928(char *self, int *v) __asm__("FUN_091b3928");

void mode0897c6b8(char *self, const int *p, const int *q) __asm__("FUN_0897c6b8");
void mode0897c6b8(char *self, const int *p, const int *q)
{
    CHBTrace t(&trace897c6b8);
    int l4, l8, l12;
    register int k __asm__("r0") = 0x88;
    if (*(int *)(self + k) == 2) {
        if (t.isEnabled(64))
            t.debug(m897c6b8a, *p + 17, *q);
        switch (*q) {
        case 0:
            l4 = 1;
            break;
        case 1:
            l4 = 0;
            break;
        }
        char *s = self + 0xf3c;
        if (*(int *)(s + 44) == -1) {
            *(int *)(s + 44) = newId0806fb00(self);
            put0897bd24(*(void **)(self + 0x4e4), &l4, p);
        } else {
            l8 = 6;
            fail091b3928(self, &l8);
        }
    } else {
        if (t.isEnabled(64))
            t.debug(m897c6b8b);
        l12 = 6;
        fail091b3928(self, &l12);
    }
}

extern const CHBTraceInfo trace897d3a4 __asm__("d_09d0626c");
extern const char m897d3a4a[] __asm__("s_096f4bb8");
extern const char m897d3a4b[] __asm__("s_096f4be0");
void act09226f48(void *o) __asm__("FUN_09226f48");
void act0898788c(char *o, int v) __asm__("FUN_0898788c");
void act091b3274(char *self, int *v) __asm__("FUN_091b3274");
int state089878f0(char *o) __asm__("FUN_089878f0");
void send08588fe0(char *o, int a, int b, int c, int d) __asm__("FUN_08588fe0");

void mode0897d3a4(char *self) __asm__("FUN_0897d3a4");
void mode0897d3a4(char *self)
{
    CHBTrace t(&trace897d3a4);
    int l4, l8;
    char *mq = self + 124;
    __asm__("" : "+r"(mq));
    int m = *(int *)mq;
    if (m == 1) {
        t.info(m897d3a4a);
        act09226f48(*(void **)(self + 0x4f4));
        l4 = m;
        ((void (*)(char *, int *))*(int *)(*(char **)self + 64 + 8))(self, &l4);
        act0898788c(self + 0xd84, 1);
    } else {
        t.info(m897d3a4b);
        l8 = 0;
        act091b3274(self, &l8);
    }
    char *o = self + 0xd84;
    if (state089878f0(o) == 2) {
        ((void (*)(char *, int))*(int *)(*(char **)self + 64 + 32))(self, 0);
        send08588fe0(o, 4, 0x30001, 0, 0);
    } else {
        ((void (*)(char *, int))*(int *)(*(char **)self + 64 + 32))(self, 1);
        send08588fe0(o, 4, 0x30001, 0, 1);
    }
}

extern const CHBTraceInfo trace897e908 __asm__("d_09d062f0");
extern const char m897e908a[] __asm__("s_096f5c58");
extern const char m897e908b[] __asm__("s_096f5c88");
extern const char m897e908c[] __asm__("s_096f5cb4");
void ctor08f7c190(char *o, char *p) __asm__("FUN_08f7c190");
void dtor08f7c1a4(char *o) __asm__("FUN_08f7c1a4");
int state0897e8a8(char *self) __asm__("FUN_0897e8a8");
int use0897bfe0(void *o, int v) __asm__("FUN_0897bfe0");
int use0897c23c(void *o) __asm__("FUN_0897c23c");

void apply0897e908(char *self, const int *p) __asm__("FUN_0897e908");
void apply0897e908(char *self, const int *p)
{
    CHBTrace t(&trace897e908);
    t.info(m897e908a, *p);
    char L[36];
    char *a = self + 0x4bc;
    ctor08f7c190(L, *(char **)(*(char **)(a + 40) + 20) + 0x140);
    if (state0897e8a8(self) == 1) {
        use0897bfe0(*(void **)(a + 40), *p);
        t.info(m897e908b);
    } else {
        use0897c23c(*(void **)(a + 40));
        t.info(m897e908c);
    }
    dtor08f7c1a4(L);
}

extern const CHBTraceInfo trace897e9c4 __asm__("d_09d062fc");
extern const char m897e9c4a[] __asm__("s_096f5ce8");
extern const char m897e9c4b[] __asm__("s_096f5d30");
extern const char m897e9c4c[] __asm__("s_096f5d78");
void put0921c1a4(void *o, int *v) __asm__("FUN_0921c1a4");
int use0897c278(void *o) __asm__("FUN_0897c278");
int use0897c1c4(void *o) __asm__("FUN_0897c1c4");
int use0897c05c(void *o) __asm__("FUN_0897c05c");

void apply0897e9c4(char *self, const int *p) __asm__("FUN_0897e9c4");
void apply0897e9c4(char *self, const int *p)
{
    CHBTrace t(&trace897e9c4);
    int l4, l8, l12;
    switch (*p) {
    case 0:
        t.info(m897e9c4a);
        l4 = 3;
        put0921c1a4(*(void **)(self + 0x5d0), &l4);
        if (state0897e8a8(self) > 1)
            use0897c1c4(*(void **)(self + 0x4e4));
        else
            use0897c05c(*(void **)(self + 0x4e4));
        break;
    case 1:
        t.info(m897e9c4b);
        l8 = 3;
        put0921c1a4(*(void **)(self + 0x5d0), &l8);
        use0897c278(*(void **)(self + 0x4e4));
        break;
    case 2:
        t.info(m897e9c4c);
        l12 = 3;
        put0921c1a4(*(void **)(self + 0x5d0), &l12);
        use0897c1c4(*(void **)(self + 0x4e4));
        break;
    }
}

extern const CHBTraceInfo trace898a944 __asm__("d_09d06ab0");
void init0898a738(char *o) __asm__("FUN_0898a738");
void fill08988868(char *l, int a, int b) __asm__("FUN_08988868");
void use0898a928(char *o, char *l) __asm__("FUN_0898a928");
char *sink089a26dc(char *o) __asm__("FUN_089a26dc");

int setup0898a944(char *self) __asm__("FUN_0898a944");
int setup0898a944(char *self)
{
    int r = 0;
    CHBTrace t(&trace898a944);
    char *a = self + 0x17c;
    int l12, l16, l20;
    char L[8];
    char *mq = *(char **)(a + 40) + 108;
    __asm__("" : "+r"(mq));
    if (*(int *)(mq + 4) == 3) {
        r = 1;
        char *b = self + 0x1cc;
        init0898a738(b);
        fill08988868(L, 7, 0);
        use0898a928(b, L);
        fill08988868(L, 8, 0);
        use0898a928(b, L);
        fill08988868(L, 9, 0);
        use0898a928(b, L);
        char *s = sink089a26dc(*(char **)(a + 40) + 0x6f8);
        char *vt = *(char **)s;
        l12 = 6;
        l16 = 0;
        l20 = 0;
        ((void (*)(char *, int *, int *, int *))*(int *)(vt + 64 + 28))(s, &l12, &l16, &l20);
    }
    return r;
}

extern const CHBTraceInfo trace898e858 __asm__("d_09d06f54");
extern const char m898e858a[] __asm__("s_096ffd20");
extern const char m898e858b[] __asm__("s_096ffd40");
extern const char m898e858c[] __asm__("s_096ffd68");
extern const char m898e858d[] __asm__("s_096ffd8c");
extern const char m898e858e[] __asm__("s_096ffdb0");
void post091b2b04(void *o, int id) __asm__("FUN_091b2b04");

void apply0898e858(char *self, const int *p, const unsigned *q) __asm__("FUN_0898e858");
void apply0898e858(char *self, const int *p, const unsigned *q)
{
    CHBTrace t(&trace898e858);
    if (*q <= 1) {
        post091b2b04(*(void **)(self + 44), 0xc000000b);
        t.info(m898e858a);
        return;
    }
    {
        int l4 = 0;
        int v = *p;
        switch (v) {
        case 0:
            t.info(m898e858b);
            l4 = v;
            break;
        case 1:
            t.info(m898e858c);
            l4 = v;
            break;
        case 2:
            t.info(m898e858d);
            l4 = v;
            break;
        default:
            t.error(m898e858e);
            break;
        }
        char *o = *(char **)(self + 44);
        ((void (*)(char *, int *))*(int *)(*(char **)o + 44))(o, &l4);
    }
}
