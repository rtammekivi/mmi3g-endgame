/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08836098 __asm__("d_09cfd328");
extern const char m1_08836098[] __asm__("s_09662c2c");
extern const char m2_08836098[] __asm__("s_09662c08");

struct ConvEntry08836098 {
    int out;
    int in;
};

int toBthsConverter(void *self, int val, const ConvEntry08836098 *tab) __asm__("FUN_08836098");
int toBthsConverter(void *self, int val, const ConvEntry08836098 *tab)
{
    CHBTrace trace(&trace08836098);
    trace.info(m1_08836098);
    int i = 0;
    while (tab[i].out != val && (tab[i].out != 12345 || tab[i].in != 0x10932))
        i++;
    int r;
    if (tab[i].out == val) {
        r = tab[i].in;
    } else {
        r = tab->in;
        trace.error(m2_08836098, val);
    }
    return r;
}
