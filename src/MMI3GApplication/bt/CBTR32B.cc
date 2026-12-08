/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace897cdc0 __asm__("d_09d0629c");
extern const char m897cdc0a[] __asm__("s_096f4944");
extern const char m897cdc0b[] __asm__("s_096f4980");
extern const char m897cdc0c[] __asm__("s_096f49bc");
void put0897bcf0(void *o, int *p) __asm__("FUN_0897bcf0");
int put0897bcb0(void *o, int *p) __asm__("FUN_0897bcb0");

void sel0897cdc0(char *self, int *p) __asm__("FUN_0897cdc0");
void sel0897cdc0(char *self, int *p)
{
    CHBTrace t(&trace897cdc0);
    int v = 0;
    char *o = *(char **)(*(char **)(self + 0x420) + 20);
    if (*(int *)(o + 0x2a0) == 2)
        v = *(int *)(o + 0x1fc);
    else
        t.warning(m897cdc0a);
    if (v) {
        put0897bcf0(*(void **)(self + 0x420), p);
        if (t.isEnabled(64))
            t.debug(m897cdc0b, *p + 17);
    } else {
        put0897bcb0(*(void **)(self + 0x420), p);
        if (t.isEnabled(64))
            t.debug(m897cdc0c, *p + 17);
    }
}

struct CountSub32B {
    char pad[52];
    int cnt;
};

void mapPut32B(void *m, const int *k, const int *v) __asm__("FUN_09219d28");
int elem084b4028(const int *l, int i) __asm__("FUN_084b4028");
void add08983980(char *self, const int *a, int x) __asm__("FUN_08983980");
int strAssign32B(void *d, const void *s) __asm__("FUN_080641d0");

int putAll08983ab4(char *self, const int *a, const int *b, const void *s) __asm__("FUN_08983ab4");
int putAll08983ab4(char *self, const int *a, const int *b, const void *s)
{
    int v = 11;
    mapPut32B(self + 16, &v, a);
    for (int i = 0; i < *b; i++) {
        int e = *a;
        if (e == 1) {
            int x = elem084b4028(b, i);
            int t = e;
            add08983980(self, &t, x);
        } else if (e == 0) {
            int x = elem084b4028(b, i);
            int t = e;
            add08983980(self, &t, x);
        }
    }
    strAssign32B(self + 308, s);
    CountSub32B *p = (CountSub32B *)(self + 252);
    return ++p->cnt;
}

extern const CHBTraceInfo trace89819e8 __asm__("d_09d061e8");
extern const char m89819e8[] __asm__("s_096f7094");
void reset08981968(char *self) __asm__("FUN_08981968");
void cancel0913bd2c(void *o, int id, void *c) __asm__("FUN_0913bd2c");
void drop0898e2a0(void *o) __asm__("FUN_0898e2a0");
void init0898e258(void *o) __asm__("FUN_0898e258");
void init0898ccb0(void *o, int a) __asm__("FUN_0898ccb0");

void reset089819e8(char *self) __asm__("FUN_089819e8");
void reset089819e8(char *self)
{
    CHBTrace t(&trace89819e8);
    t.info(m89819e8);
    reset08981968(self);
    void *c = self ? self + 0x394 : 0;
    cancel0913bd2c(*(void **)(self + 0x5d4), 0xc0000001, c);
    char *a = self + 0x4bc;
    if (*(void **)(a + 40))
        drop0898e2a0(*(void **)(a + 40));
    char *b = self + 0x3fc;
    char *o = *(char **)(b + 36);
    if (o)
        ((void (*)(char *))*(int *)(*(char **)o + 0x16c))(o);
    *(char **)(a + 40) = self + 0x484;
    init0898e258(self + 0x484);
    *(char **)(b + 36) = b;
    ((void (*)(char *))*(int *)(*(char **)b + 0x168))(b);
    init0898ccb0(self + 0x5d8, 1);
    ((void (*)(char *))*(int *)(*(char **)self + 0x130))(self);
}

extern const CHBTraceInfo trace8982078 __asm__("d_09d061f4");
extern const char m8982078[] __asm__("s_096f7180");

void reset08982078(char *self) __asm__("FUN_08982078");
void reset08982078(char *self)
{
    CHBTrace t(&trace8982078);
    t.info(m8982078);
    reset08981968(self);
    void *c = self ? self + 0x394 : 0;
    cancel0913bd2c(*(void **)(self + 0x5d4), 0xc0000001, c);
    char *a = self + 0x4bc;
    if (*(void **)(a + 40))
        drop0898e2a0(*(void **)(a + 40));
    char *b = self + 0x3fc;
    char *o = *(char **)(b + 36);
    if (o)
        ((void (*)(char *))*(int *)(*(char **)o + 0x16c))(o);
    *(char **)(a + 40) = self + 0x424;
    init0898e258(self + 0x424);
    char *q = self + 0x3c0;
    *(char **)(b + 36) = q;
    ((void (*)(char *))*(int *)(*(char **)q + 0x168))(q);
    init0898ccb0(self + 0x5d8, 2);
    ((void (*)(char *))*(int *)(*(char **)self + 0x130))(self);
}

extern const CHBTraceInfo trace897cc0c __asm__("d_09d062cc");
extern const char m897cc0ca[] __asm__("s_096f4874");
extern const char m897cc0cb[] __asm__("s_096f48a4");
extern const char m897cc0cc[] __asm__("s_096f48d4");
extern const char m897cc0cd[] __asm__("s_096f48dc");
extern const char m897cc0ce[] __asm__("s_096f48e4");
void set0897bc7c(void *o, int *v) __asm__("FUN_0897bc7c");

void mode0897cc0c(char *self, const int *p) __asm__("FUN_0897cc0c");
void mode0897cc0c(char *self, const int *p)
{
    CHBTrace t(&trace897cc0c);
    t.info(m897cc0ca, *p);
    char *sb = self + 108;
    __asm__("" : "+r"(sb));
    if (((int *)sb)[1] == 3) {
        int w = 0;
        switch (*p) {
        case 0:
            w = 1;
            *(int *)(self + 0xf44) = 1;
            break;
        case 1:
            *(int *)(self + 0xf44) = 0;
            break;
        default:
            t.error(m897cc0cb);
            break;
        }
        set0897bc7c(*(void **)(self + 0x420), &w);
        ((void (*)(char *, const int *))*(int *)(*(char **)self + 64 + 4))(self, p);
    } else {
        t.info(m897cc0ce, *p, *p == 0 ? m897cc0cc : m897cc0cd);
        ((void (*)(char *, const int *))*(int *)(*(char **)self + 64 + 4))(self, p);
    }
}

extern const CHBTraceInfo trace883333c __asm__("d_09cfd13c");
extern const char m883333ca[] __asm__("s_096615f4");
extern const char m883333cb[] __asm__("s_09661628");
extern const char s883333c[] __asm__("s_09662854");
int name08825314(int o) __asm__("FUN_08825314");
int name08825140(const char *s, int a) __asm__("FUN_08825140");
void sleep08080784(int ms) __asm__("FUN_08080784");
int post088322ac(char *o, int *v) __asm__("FUN_088322ac");

void reply0883333c(char *self, int a) __asm__("FUN_0883333c");
void reply0883333c(char *self, int a)
{
    CHBTrace t(&trace883333c);
    int l4, l8, l12;
    char *sub = self + 64;
    int n = name08825314(*(int *)(sub + 12));
    t.info(m883333ca, n, name08825140(s883333c, a));
    if (a != 0x205) {
        char *vt = *(char **)self;
        l4 = 1;
        ((void (*)(char *, int *))*(int *)(vt + 64 + 52))(self, &l4);
    } else {
        sleep08080784(1000);
        t.info(m883333cb, name08825314(*(int *)(sub + 12)));
        char *q = self + 124;
        __asm__("" : "+r"(q));
        int z = *(int *)(q + 4);
        if (z) {
            l8 = 1;
            post088322ac(self + 20, &l8);
        } else {
            l12 = z;
            post088322ac(self + 20, &l12);
        }
    }
}
