/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0860bbf0 __asm__("d_09ce3138");
extern const char fmtA0860bbf0[] __asm__("s_095a5bf0");
extern const char fmtB0860bbf0[] __asm__("s_095a5c10");
void a08718b30(char *p, unsigned a, int b) __asm__("FUN_08718b30");
struct Vt0860bbf0 {
    char m_pad[0xdc];
};
void f0860bbf0(char *self, int kind, unsigned long long code, int *ptr) __asm__("FUN_0860bbf0");

void f0860bbf0(char *self, int kind, unsigned long long code, int *ptr)
{
    CHBTrace trace(&ti0860bbf0);
    int bad = (kind != 3) | (code != 0x120004ULL);
    if (bad)
        return;
    if (*ptr) {
        trace.info(fmtA0860bbf0, *ptr);
        int vt = *(int *)self;
        (*(void (**)(char *, int))(vt + 0xdc))(self, 0);
    } else {
        trace.info(fmtB0860bbf0);
        a08718b30(self + 0x3a8, 0x80000004, 0);
    }
}
