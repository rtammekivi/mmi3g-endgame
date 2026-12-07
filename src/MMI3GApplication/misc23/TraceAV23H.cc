/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN1SD1Ev=0x0807d524 */
#include "CHBTrace.h"
void operator delete(void *);

struct S {
    ~S();
    int m[6];
};
extern const CHBTraceInfo ti[] __asm__("d_09cdc24c");
extern char s1[] __asm__("d_0951a300");
extern char s2[] __asm__("d_0951a330");
extern char s3[] __asm__("d_09519ca4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int c(char *) __asm__("FUN_0843cf3c");
S getS(char *) __asm__("FUN_08409f90");
void g(char *) __asm__("FUN_0836dbf4");
int w(char *) __asm__("FUN_080b40c0");
void f0843dff0(char *self) __asm__("FUN_0843dff0");

void f0843dff0(char *self)
{
    CHBTrace t(ti);
    if (c(*(char **)(self + 56))) {
        S x = getS(*(char **)(self + 56));
        g(*(char **)(self + 56));
        if (*(char **)(self + 64) && *(char **)(self + 48)) {
            unsigned char v = w(*(char **)(self + 52));
            unsigned char *p = *(unsigned char **)(self + 48);
            char *o = *(char **)(self + 64);
            char *vt = *(char **)o;
            (*(void (**)(char *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, S *))(vt + 48))(o, p[0], p[1], p[2], *(unsigned short *)(self + 20) >> 8, (unsigned char)*(unsigned short *)(self + 20), p[3], v, &x);
            unsigned char *p2 = *(unsigned char **)(self + 48);
            unsigned r = p2[0] << 24 | p2[1] << 16 | p2[2];
            (*(void (**)(char *, unsigned, unsigned, int))(**(char ***)(self + 64) + 12))(*(char **)(self + 64), *(unsigned short *)(self + 20) << 16 | p2[3], r, 0);
            operator delete(*(char **)(self + 48));
            *(char **)(self + 48) = 0;
        } else
            t.warning(s1);
    } else {
        hbAssertFailed(0x2fa, s3);
        t.warning(s2);
    }
}
