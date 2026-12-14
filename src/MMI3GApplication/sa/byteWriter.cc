/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void wb09078ddc(void *s, const char *c) __asm__("FUN_0832bf24");
void f09078ddc(void *s, char flag, int v) __asm__("FUN_09078ddc");
void f09078ddc(void *s, char flag, int v)
{
    char b[3];
    for (signed char i = 0; i < 3; i++) {
        b[0] = 0;
        wb09078ddc(s, &b[0]);
    }
    b[1] = flag;
    wb09078ddc(s, &b[1]);
    if (flag) {
        for (signed char i = 3; i >= 0; i--) {
            char c = v >> (i * 8);
            b[2] = c;
            wb09078ddc(s, &b[2]);
        }
    }
}

struct X09078fa0 {
    char *m_0;
};
extern CHBTraceInfo trace09078fa0 __asm__("d_09d7e3d0");
extern const char fmt09078fa0[] __asm__("s_0998d9d0");
void hdr09078fa0(X09078fa0 *self, char *p) __asm__("FUN_0837d6bc");
void f09078fa0(X09078fa0 *self, const int *v) __asm__("FUN_09078fa0");
void f09078fa0(X09078fa0 *self, const int *v)
{
    CHBTrace trace(&trace09078fa0);
    hdr09078fa0(self, self->m_0 + 12);
    f09078ddc(self, 3, 4);
    trace.info(fmt09078fa0, *v);
    for (signed char i = 3; i >= 0; i--) {
        char c = *v >> (i * 8);
        wb09078ddc(self, &c);
    }
}
