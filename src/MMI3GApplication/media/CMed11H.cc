/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t08775b68 __asm__("d_09cf7d50");
extern const char m08775b68a[] __asm__("s_095e9224");
extern const char m08775b68b[] __asm__("s_095e8920");
void h087a0d98(void *o, const int &v) __asm__("FUN_087a0d98");
int h087a0dc4(void *o) __asm__("FUN_087a0dc4");

void f08775b68(char *self, int store, unsigned short *val) __asm__("FUN_08775b68");
void f08775b68(char *self, int store, unsigned short *val)
{
    CHBTrace trace(&t08775b68);
    if (store) {
        int v = *val;
        h087a0d98(self + 0x190c, v);
        trace.info(m08775b68a, *val);
    } else {
        int r = h087a0dc4(self + 0x190c);
        *val = r;
        trace.info(m08775b68b, (unsigned short)r);
    }
}
