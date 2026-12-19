/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo traceB4 __asm__("d_09d835b4");
extern const char seeb8[] __asm__("s_099eeeb8");
extern const char seedc[] __asm__("s_099eeedc");
int openSession(void *h, void *a, void *b, void *c) __asm__("FUN_0804b190");
struct Sess {
    char pad[8];
    void *h;
    int m12;
    int open;
};
int f0923aa98(Sess *self, void *a, void *b, void *c) __asm__("FUN_0923aa98");
int f0923aa98(Sess *self, void *a, void *b, void *c)
{
    int rc = 0;
    CHBTrace t(&traceB4);
    bool bad = (a == 0) | (b == 0);
    if (bad || c == 0)
        t.error(seeb8);
    else if (!self->h) {
        if (self->open == 1) {
            t.error(seedc);
            self->open = 0;
        }
    } else {
        rc = openSession(self->h, a, b, c);
        self->open = 1;
    }
    return rc;
}
