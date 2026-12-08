/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Z0892a24c {
    int m[4];
    unsigned count;
    unsigned skip;
    unsigned char *data() __asm__("FUN_0807d964");
};
extern const CHBTraceInfo i0892a24c __asm__("d_09d04498");
extern const char fmt0892a24c[] __asm__("s_096d4de8");

void f0892a24c(char *, Z0892a24c *z, int *out) __asm__("FUN_0892a24c");
void f0892a24c(char *, Z0892a24c *z, int *out)
{
    CHBTrace t(&i0892a24c);
    unsigned n = z->count > z->skip ? z->count - z->skip : 0;
    unsigned char *p = z->data();
    *out = 0;
    for (unsigned char i = 0; i < n; i++) {
        int a = p[i] != 112;
        int b = p[i] != 0xf0;
        if (a & b)
            ++*out;
    }
    t.info(fmt0892a24c, n, *out);
}
