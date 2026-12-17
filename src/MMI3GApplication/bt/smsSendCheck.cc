/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897e654 __asm__("d_09d06098");
extern const char m_0897e654[] __asm__("s_096f5bf0");
int count0897e5f4(char *self) __asm__("FUN_0897e5f4");
void send0897bc48(void *o, int *v) __asm__("FUN_0897bc48");

static inline const int &fld(char *p, int off) { return *(int *)(p + off); }
struct St0897e654 {
    int m_0;
    int m_4;
};

void f0897e654(char *self) __asm__("FUN_0897e654");
void f0897e654(char *self)
{
    CHBTrace trace(&trace0897e654);
    char *c = self + 0x3fc;
    char *p = *(char **)(*(char **)(c + 36) + 20);
    int st = fld(p, 0x25c);
    int on = fld(p, 0x98);
    St0897e654 *st0 = (St0897e654 *)(self + 108);
    __asm__("" : "+r"(st0));
    if (st0->m_4 == 3)
        if (st == 2)
            if (count0897e5f4(self) > 0)
                if (on) {
                    void *o = *(void **)(c + 36);
                    int v = 0;
                    send0897bc48(o, &v);
                    trace.info(m_0897e654);
                }
}
