/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08988bd8 __asm__("d_09d06aa4");
extern const char m1_08988bd8[] __asm__("s_096fd0a4");
extern const char m2_08988bd8[] __asm__("s_096fd0c4");
void read08988a18(char *self, int *c, int *d, int *e, int *a, int *b) __asm__("FUN_08988a18");
void start08094afc(void *t, int ms, int rep) __asm__("FUN_08094afc");

static inline const int &fld(char *p, int off) { return *(int *)(p + off); }
static inline void set(char *p, int off, const int &v) { *(int *)(p + off) = v; }

void f08988bd8(char *self) __asm__("FUN_08988bd8");
void f08988bd8(char *self)
{
    CHBTrace trace(&trace08988bd8);
    int a, b, c, d, e;
    c = 0;
    d = 0;
    e = 0;
    a = 0;
    b = 0;
    read08988a18(self, &c, &d, &e, &a, &b);
    trace.info(m1_08988bd8);
    if (c && fld(self, 0x1e8) > 0) {
        trace.info(m2_08988bd8, 2000);
        start08094afc((void *)fld(self, 0x1e4), 2000, 1);
    } else {
        set(self, 0x210, 0);
    }
}
