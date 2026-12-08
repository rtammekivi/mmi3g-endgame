/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct El08778994 {
    char m_b[28];
    void init() __asm__("FUN_09077a40");
    void fini() __asm__("FUN_087743ec");
};

struct Lst08778994 {
    char m_b[40];
    void add(El08778994 *e) __asm__("FUN_08778968");
};

void pre08778994(char *p, Lst08778994 *l) __asm__("FUN_087a6fe8");
void *at08778994(Lst08778994 *l, int i) __asm__("FUN_08777c78");
int fl08778994(char *p, void *e) __asm__("FUN_087a66f4");
int fl08778994b(char *p) __asm__("FUN_087a5794");

extern const CHBTraceInfo trace08778994 __asm__("d_09cf7d8c");
extern const char s08778994[] __asm__("s_095e9b70");

void fn08778994(char *self, Lst08778994 *l, int arg) __asm__("FUN_08778994");
void fn08778994(char *self, Lst08778994 *l, int arg)
{
    CHBTrace trace(&trace08778994);
    if (*(int *)(self + 0x1ae0)) {
        char *q = self + 20;
        __asm__("" : "+r"(q));
        int k = 0xbc; __asm__("" : "+r"(k)); if (*(int *)(q + k) && (k += 16, *(int *)(q + k)) == 1) {
            pre08778994(self + 0x33c, l);
            unsigned n = *(unsigned *)l;
            for (unsigned i = 0; i < n;) {
                void *e = at08778994(l, i);
                *(int *)((char *)e + 24) |= fl08778994(self + 0x33c, at08778994(l, i++));
            }
        }
        {
            El08778994 e;
            e.init();
            *(int *)(e.m_b + 16) = 12;
            *(int *)(e.m_b + 24) |= fl08778994b(self + 0x33c);
            l->add(&e);
            trace.info(s08778994, *(int *)(e.m_b + 24));
            e.fini();
        }
    }
    (*(void (**)(char *, Lst08778994 *, int))(*(char **)(self + 20) + 156))(self + 20, l, arg);
}
