/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

extern const CHBTraceInfo ti[] __asm__("d_09cdc24c");
extern char s1[] __asm__("d_09519f64");
extern char s2[] __asm__("d_09519f98");
extern char s3[] __asm__("d_09519fd0");
extern char s4[] __asm__("d_0951a008");
void g(char *, int) __asm__("FUN_084406ec");
int h(char *, unsigned, unsigned) __asm__("FUN_0843d3b8");
void f0843da00(char *self, int a) __asm__("FUN_0843da00");

void f0843da00(char *self, int a)
{
    CHBTrace t(ti);
    char *kp = self + 20;
    t.info(s1, *(unsigned short *)kp, a);
    g(self + 68, a);
    switch (a) {
    case 0: {
        unsigned char *p = *(unsigned char **)(self + 44);
        if (p) {
            t.info(s2, p, p[0], p[1]);
            h(self, (*(unsigned char **)(self + 44))[0], (*(unsigned char **)(self + 44))[1]);
        }
        break;
    }
    case 1: {
        unsigned char *p = *(unsigned char **)(self + 44);
        if (p) {
            t.info(s3, p, p[0], p[1]);
            if (*(char **)(self + 64)) {
                char *d = *(char **)(self + 44);
                char *q = d;
                unsigned hi = (unsigned char)*q++ << 8;
                unsigned v = (unsigned char)*q | hi;
                operator delete(d);
                char *o = *(char **)(self + 64);
                *(char **)(self + 44) = 0;
                (*(void (**)(char *, unsigned, unsigned, int))(*(char **)o + 8))(o, *(unsigned short *)kp, v, 2);
            } else
                t.error(s4);
        }
        break;
    }
    }
}
