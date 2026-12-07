/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);
extern char vt0892a168[] __asm__("d_096d4c50");
void p0892a168_a(void *) __asm__("FUN_0892a098");
void p0892a168_b(const char *) __asm__("FUN_0808a01c");
void p0892a168_c(const char *) __asm__("FUN_08de7ba4");
extern const char sa0892a168[] __asm__("s_096d4da8");
extern const char sb0892a168[] __asm__("s_096d4dbc");
void p0892a168_d(void *) __asm__("FUN_08de84dc");
void p0892a168_e(void *) __asm__("FUN_0808addc");
void p0892a168_f(void *) __asm__("FUN_08953a78");
void d0892a168(char *self) __asm__("FUN_0892a168");
void d0892a168(char *self)
{
    char *b = self + 100;
    char *c = self + 116;
    *(char **)self = vt0892a168;
    *(char **)b = vt0892a168 + 64;
    *(char **)c = vt0892a168 + 84;
    p0892a168_a(self);
    p0892a168_b(sa0892a168);
    p0892a168_c(sb0892a168);
    p0892a168_d(c);
    p0892a168_e(b);
    p0892a168_f(self);
}
extern char vt08920c24[] __asm__("d_096ce9e8");
extern const char s08920c24[] __asm__("d_096cea48");
void p08920c24_a(void *) __asm__("FUN_08920b3c");
void p08920c24_b(const void *) __asm__("FUN_091755d0");
void p08920c24_c(const void *) __asm__("FUN_09177958");
void p08920c24_d(void *) __asm__("FUN_091784a8");
void p08920c24_e(void *) __asm__("FUN_09175c78");
void p08920c24_f(void *) __asm__("FUN_08953a78");
void d08920c24(char *self) __asm__("FUN_08920c24");
void d08920c24(char *self)
{
    char *b = self + 100;
    char *c = self + 116;
    *(char **)self = vt08920c24;
    *(char **)b = vt08920c24 + 64;
    *(char **)c = vt08920c24 + 84;
    p08920c24_a(self);
    p08920c24_b(s08920c24);
    p08920c24_c(s08920c24);
    p08920c24_d(c);
    p08920c24_e(b);
    p08920c24_f(self);
}

extern char vt08532d3c[] __asm__("d_0955193c");
void a08532d3c(char *) __asm__("FUN_085378a0");
void r08532d3c(char *) __asm__("FUN_085339b8");
void b08532d3c(char *) __asm__("FUN_085374bc");
void d08532d3c(char *self) __asm__("FUN_08532d3c");
void d08532d3c(char *self)
{
    *(char **)self = vt08532d3c;
    a08532d3c(self);
    char *s = self + 124;
    char *p = *(char **)(s + 4);
    if (p) {
        r08532d3c(p);
        operator delete(p);
    }
    *(int *)(s + 4) = 0;
    b08532d3c(self);
}
