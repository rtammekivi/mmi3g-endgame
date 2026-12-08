/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X08914768C1Ev=0x0835cd10 _ZN9X08914768D1Ev=0x0835cd58 */
#include "CHBTrace.h"

struct X08914768 {
    int m[4];
    X08914768() __asm__("FUN_0835cd10");
    ~X08914768() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i08914768 __asm__("d_09d03bd4");
extern const char sA08914768[] __asm__("s_096c6cc8");
extern const char sB08914768[] __asm__("s_096c6d00");
void g08914768(char *, long long *, int) __asm__("FUN_089140e0");

void f08914768(char *self, long long *a) __asm__("FUN_08914768");
void f08914768(char *self, long long *a)
{
    CHBTrace t(&i08914768);
    t.info(sA08914768, *a);
    X08914768 x;
    switch (*a) {
    case 0x11000b:
    case 0x110010:
    case 0x110011:
    case 0x110012:
    case 0x140020:
    case 0x140021:
    case 0x140022:
    case 0x140023:
    case 0x140026:
    case 0x140027:
    case 0x140029:
    case 0x14002a:
    case 0x14002b:
    case 0x14002f:
    case 0x140030:
    case 0x140031:
        g08914768(self, a, 0);
        break;
    default: {
        t.warning(sB08914768, *a);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l0 = 3;
        int l1 = 2;
        (*(void (**)(char *, int *, long long *, X08914768 *, int *))(vt + 64 + 36))(p, &l0, a, &x, &l1);
    }
    }
}
