/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4TmpEC1Ev=0x087370b8 _ZN4TmpED1Ev=0x08737078 */
#include "CHBTrace.h"

struct TmpE {
    TmpE();
    ~TmpE();
    int d[22];
};

extern const CHBTraceInfo trace897e0ac __asm__("d_09d06128");
extern const char m0[] __asm__("s_096f56d4");
extern const char m1[] __asm__("s_096f56f4");
extern const char m2[] __asm__("s_096f5714");
extern const char m3[] __asm__("s_096f5734");
extern const char m4[] __asm__("s_096f5754");
extern const char m5[] __asm__("s_096f5774");
extern const char me[] __asm__("s_096f5794");

typedef void (*Fn2)(char *, int);
typedef void (*Fn3)(char *, int, TmpE *);

void dispatch0897e0ac(char *self, int *a, int arg) __asm__("FUN_0897e0ac");
void dispatch0897e0ac(char *self, int *a, int arg)
{
    CHBTrace trace(&trace897e0ac);
    TmpE tmp;
    switch (*a) {
    case 0:
        ((Fn3) * (int *)(*(char **)self + 0xdc))(self, arg, &tmp);
        trace.info(m0);
        break;
    case 3:
        ((Fn2) * (int *)(*(char **)self + 0xe0))(self, arg);
        trace.info(m1);
        break;
    case 4:
        ((Fn2) * (int *)(*(char **)self + 0xe4))(self, arg);
        trace.info(m2);
        break;
    case 5:
        ((Fn2) * (int *)(*(char **)self + 0xe8))(self, arg);
        trace.info(m3);
        break;
    case 6:
        ((Fn2) * (int *)(*(char **)self + 0xec))(self, arg);
        trace.info(m4);
        break;
    case 7:
        ((Fn2) * (int *)(*(char **)self + 0xf0))(self, arg);
        trace.info(m5);
        break;
    default:
        trace.error(me, *a);
        break;
    }
}
