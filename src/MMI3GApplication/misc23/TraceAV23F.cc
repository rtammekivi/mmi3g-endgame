/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

extern const CHBTraceInfo ti[] __asm__("d_09cdc24c");
extern char s1[] __asm__("d_0951a1f4");
extern char s2[] __asm__("d_0951a224");
extern char s3[] __asm__("d_0951a268");
void g(char *) __asm__("FUN_0836dbf4");
int h(char *, unsigned, unsigned) __asm__("FUN_0843d3b8");
void f0843ddf4(char *self) __asm__("FUN_0843ddf4");

void f0843ddf4(char *self)
{
    CHBTrace t(ti);
    char *kp = self + 20;
    t.warning(s1, *(unsigned short *)kp);
    g(*(char **)(self + 52));
    unsigned char *p = *(unsigned char **)(self + 44);
    if (p) {
        if (*(char **)(self + 64))
            (*(void (**)(char *, unsigned, unsigned, unsigned, unsigned))(**(char ***)(self + 64) + 28))(*(char **)(self + 64), p[0], p[1], *(unsigned short *)kp >> 8, (unsigned char)*(unsigned short *)kp);
        if (*(unsigned *)(self + 40) <= *(unsigned *)(self + 28)) {
            h(self, (*(unsigned char **)(self + 44))[0], (*(unsigned char **)(self + 44))[1]);
        } else if (*(char **)(self + 64)) {
            char *d = *(char **)(self + 44);
            char *q = d;
            unsigned hi = (unsigned char)*q++ << 8;
            unsigned v = (unsigned char)*q | hi;
            operator delete(d);
            *(char **)(self + 44) = 0;
            t.error(s2, *(unsigned short *)kp);
            (*(void (**)(char *, unsigned, unsigned, int))(**(char ***)(self + 64) + 8))(*(char **)(self + 64), *(unsigned short *)kp, v, 0);
        } else
            t.warning(s3);
    } else
        t.warning(s3);
}
