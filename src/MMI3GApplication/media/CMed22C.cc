/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CMSKeyXC1Ev=0x091825b2 _ZN7CMSKeyXD1Ev=0x091825ec */
#include "CHBTrace.h"

struct CMSKeyX {
    CMSKeyX();
    ~CMSKeyX();
    long long m_id;
    int m_a;
};

extern const CHBTraceInfo t0877f1c8 __asm__("d_09cf860c");
extern const char g09cf8344[] __asm__("d_09cf8344");
extern const char g09cf8334[] __asm__("d_09cf8334");
extern const char s095ede6c[] __asm__("s_095ede6c");
void rc807c07c(const char *a, const char *b, int *v) __asm__("FUN_0807c07c");
void *g0918547c(const char *s) __asm__("FUN_0918547c");
void h09185764(void *o, long long id, int a) __asm__("FUN_09185764");

int f0877f1c8() __asm__("FUN_0877f1c8");
int f0877f1c8()
{
    CHBTrace trace(&t0877f1c8);
    int a = 0;
    rc807c07c(g09cf8344, g09cf8334, &a);
    void *o = g0918547c(s095ede6c);
    if (o) {
        CMSKeyX k;
        k.m_a = a;
        k.m_id = 0;
        h09185764(o, k.m_id, k.m_a);
    }
    return 0;
}
