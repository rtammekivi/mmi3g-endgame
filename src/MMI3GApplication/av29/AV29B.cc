/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct TVSel {
    int m_0;
    int m_4;
};

extern const CHBTraceInfo t3cf4 __asm__("d_09d08640");
extern const char s3cf4[] __asm__("s_09716a8c");
int convH3cf4(char *self, const int &v) __asm__("FUN_089b5f68");
int convI3cf4(char *self, const TVSel &v) __asm__("FUN_089b5ee4");

void f089b3cf4(char *self) __asm__("FUN_089b3cf4");
void f089b3cf4(char *self)
{
    CHBTrace trace(&t3cf4);
    char *sub = *(char **)(self + 0x36c);
    int mode = *(int *)(sub + 0x22c);
    const TVSel &ref = *(TVSel *)(sub + 0x11c);
    TVSel sel = ref;
    if (mode == 2) {
        int x = convH3cf4(self, sel.m_0);
        int y = convI3cf4(self, sel);
        trace.info(s3cf4, x, y);
        (*(void (**)(char *, int *))(*(char **)self + 48))(self, &x);
        (*(void (**)(char *, int *))(*(char **)self + 52))(self, &y);
    }
}

extern const CHBTraceInfo t3608 __asm__("d_09d086d0");
extern const char s3608[] __asm__("s_097168c0");
void set3608(char *o, int x) __asm__("FUN_08478068");

void f089b3608(char *self) __asm__("FUN_089b3608");
void f089b3608(char *self)
{
    CHBTrace trace(&t3608);
    char *p = self + 0x33c;
    char *q = *(char **)(p + 48);
    int a = *(int *)(q + 0x200);
    const int &rb = *(int *)(q + 0xb0);
    int b = rb;
    if (a == 2) {
        trace.info(s3608, b);
        if (b) {
            set3608(*(char **)(p + 48), 1);
            int u = a;
            (*(void (**)(char *, int *))(*(char **)self + 16))(self, &u);
        } else {
            char *vt = *(char **)self;
            int w = 1;
            (*(void (**)(char *, int *))(vt + 16))(self, &w);
        }
    }
}

extern const CHBTraceInfo t3794 __asm__("d_09d08688");
extern const char s3794a[] __asm__("s_097168d4");
extern const char s3794b[] __asm__("s_097168f8");
int convG3794(char *self, int v) __asm__("FUN_089b2438");
void f3794(char *self, const int &v) __asm__("FUN_089b2324");

void f089b3794(char *self) __asm__("FUN_089b3794");
void f089b3794(char *self)
{
    CHBTrace trace(&t3794);
    char *q = *(char **)(self + 0x36c);
    int mode = *(int *)(q + 0x218);
    unsigned char b = *(unsigned char *)(q + 0xdc);
    int out = 3;
    if (mode == 2) {
        switch (b) {
        case 0:
            if (*(int *)(self + 0x1f0) == 2) {
                const int &g = *(int *)(self + 0x98);
                int v = convG3794(self, g);
                f3794(self, v);
            }
            out = b;
            break;
        case 1:
            out = b;
            break;
        case 2:
            out = b;
            break;
        }
        if (out != 3) {
            trace.info(s3794a, out);
            (*(void (**)(char *, int *))(*(char **)self + 28))(self, &out);
        } else {
            trace.warning(s3794b, (int)b);
        }
    }
}

extern const CHBTraceInfo t6be4 __asm__("d_09d087d8");
extern const char s6be4_1[] __asm__("s_09718550");
extern const char s6be4_2[] __asm__("s_0971857c");
extern const char s6be4_3[] __asm__("s_097185a8");
extern const char s6be4_4[] __asm__("s_097185d4");
extern const char s6be4_5[] __asm__("s_09718608");
extern const char s6be4_6[] __asm__("s_09718630");
extern const char s6be4_7[] __asm__("s_0971865c");
extern const char s6be4_8[] __asm__("s_09718688");
extern const char s6be4_9[] __asm__("s_097186bc");
void send6be4(char *o, const int *p) __asm__("FUN_08478290");

void f089b6be4(char *self, const int *b, const int *c) __asm__("FUN_089b6be4");
void f089b6be4(char *self, const int *b, const int *c)
{
    CHBTrace trace(&t6be4);
    int a = 255;
    switch (*c) {
    case 1:
        trace.info(s6be4_1);
        a = 0;
        break;
    case 2:
        trace.info(s6be4_2);
        a = 1;
        break;
    case 3:
        trace.info(s6be4_3);
        a = 2;
        break;
    default:
        trace.info(s6be4_4);
        break;
    }
    switch (*b) {
    case 0:
        trace.info(s6be4_5);
        break;
    case 1:
        trace.info(s6be4_6);
        break;
    case 2:
        trace.info(s6be4_7);
        break;
    default:
        trace.info(s6be4_8);
        a = 255;
        break;
    }
    if (*b == *(int *)(self + 0xdc)) {
        if (a != 255) {
            trace.info(s6be4_9, a);
            send6be4(*(char **)(self + 0x36c), &a);
            f3794(self, *c);
        }
    }
}
