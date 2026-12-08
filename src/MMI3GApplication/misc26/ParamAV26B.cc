/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN9T08437788C1Ev=0x084376ec */
#include "CHBTrace.h"

struct T08437788 {
    T08437788();
    int f(const int &, const int &, const int &, unsigned char, unsigned short, unsigned short) __asm__("FUN_08436f00");
    int m[7];
};
extern const CHBTraceInfo tiW __asm__("d_09cdc23c");
extern const char m08437788[] __asm__("s_095183a0");
extern T08437788 *gInst08437788 __asm__("d_09cdc248");
extern char t0[] __asm__("d_09cdc220");
extern char n0[] __asm__("d_09cdc210");
extern char n1[] __asm__("d_09cdc200");
extern char n2[] __asm__("d_09cdc1f0");
extern char n3[] __asm__("d_09cdc1e0");
extern char n4[] __asm__("d_09cdc1d0");
extern char n5[] __asm__("d_09cdc1c0");
void rd(char *, char *, int *) __asm__("FUN_0807c07c");
int f08437788() __asm__("FUN_08437788");

int f08437788()
{
    CHBTrace t(&tiW);
    t.info(m08437788);
    int a = -1;
    int b = -1;
    int c = -1;
    int d = -1;
    int e = -1;
    int f = -1;
    rd(t0, n0, &a);
    rd(t0, n1, &b);
    rd(t0, n2, &c);
    rd(t0, n3, &d);
    rd(t0, n4, &e);
    rd(t0, n5, &f);
    if (!gInst08437788)
        gInst08437788 = new T08437788;
    if (gInst08437788)
        gInst08437788->f((int)a, (int)b, (int)c, d, e, f);
    return 0;
}
