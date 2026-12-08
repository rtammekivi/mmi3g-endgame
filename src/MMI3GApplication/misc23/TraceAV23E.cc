/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

extern const CHBTraceInfo ti[] __asm__("d_09cdc24c");
extern char s1[] __asm__("d_0951a070");
int g(char *) __asm__("FUN_0809d03c");
void f0843dbc4(char *self) __asm__("FUN_0843dbc4");

void f0843dbc4(char *self)
{
    CHBTrace t(ti);
    char *kp = self + 20;
    t.info(s1, *(unsigned short *)kp);
    if (*(char **)(self + 48)) {
        if (*(char **)(self + 64)) {
            unsigned a = g(*(char **)(self + 56) + 0x1b0) << 24;
            unsigned b = (unsigned char)g(*(char **)(self + 56) + 0x1c8);
            unsigned char *p = *(unsigned char **)(self + 48);
            unsigned r = a | b << 16 | p[2];
            (*(void (**)(char *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned))(**(char ***)(self + 64) + 40))(*(char **)(self + 64), p[0], p[1], p[2], *(unsigned short *)kp >> 8, (unsigned char)*(unsigned short *)kp, p[3]);
            (*(void (**)(char *, unsigned, unsigned, int))(**(char ***)(self + 64) + 12))(*(char **)(self + 64), *(unsigned short *)kp << 16 | (*(unsigned char **)(self + 48))[3], r, 1);
            operator delete(*(char **)(self + 48));
            *(char **)(self + 48) = 0;
        }
    }
}
