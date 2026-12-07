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
