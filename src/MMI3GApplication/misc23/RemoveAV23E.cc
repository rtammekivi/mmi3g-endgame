/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

extern const CHBTraceInfo ti[] __asm__("d_09cdc23c");
extern char s1[] __asm__("d_09519650");
char **at(char *, int) __asm__("FUN_0805f3e4");
void rm(char *, int, int) __asm__("FUN_080772e0");
int g(char *, int) __asm__("FUN_08438610");
int h(char *, char *) __asm__("FUN_0843bba4");
static inline int pk(unsigned char a, unsigned char b)
{
    return a << 8 | b;
}
void f0843c3f0(char *self) __asm__("FUN_0843c3f0");

void f0843c3f0(char *self)
{
    CHBTrace t(ti);
    t.info(s1);
    int k = 105;
    for (int i = ((int *)self)[k] - 1; i >= 0; i--) {
        char *l = self + 0x1a4;
        char *b;
        unsigned char hi, lo;
        if (*(int *)(*at(l, i) + 4) == 0 && (b = *at(l, i) + 12, (hi = b[0], lo = b[1], g(self, lo | hi << 8)))) {
            if (!h(self, *at(l, i)))
                operator delete(*at(l, i));
            rm(l, i, i);
        }
    }
}
