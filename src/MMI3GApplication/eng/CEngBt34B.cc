/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i08913fac __asm__("d_09d03be0");
extern const char sA08913fac[] __asm__("s_096c6a64");
extern const char sB08913fac[] __asm__("s_096c631c");
void g08913fac(char *, long long *, int *, int) __asm__("FUN_089133e4");

void f08913fac(char *self, long long *a, int *v) __asm__("FUN_08913fac");
void f08913fac(char *self, long long *a, int *v)
{
    CHBTrace t(&i08913fac);
    t.info(sA08913fac, *a);
    switch (*a) {
    case 0x11000b:
    case 0x140020:
    case 0x140021:
    case 0x140022:
    case 0x140023:
    case 0x140026:
    case 0x140027:
    case 0x140029:
    case 0x14002a:
    case 0x14002b:
    case 0x140030:
    case 0x140031:
        g08913fac(self, a, v, 0);
        break;
    default: {
        t.warning(sB08913fac, *a);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l0 = 3;
        int l1 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 64 + 32))(p, &l0, a, &l1);
    }
    }
}

extern const CHBTraceInfo i089132b4 __asm__("d_09d03bc8");
extern const char sA089132b4[] __asm__("s_096c64e0");
extern const char sB089132b4[] __asm__("s_096c61dc");
extern const char sC089132b4[] __asm__("s_096c61f8");
extern const char sD089132b4[] __asm__("s_096c6518");
extern const char sE089132b4[] __asm__("s_096c6560");
void g089132b4(char *, long long *, int *, int) __asm__("FUN_08912f30");

void f089132b4(char *self, long long *a, int *v) __asm__("FUN_089132b4");
void f089132b4(char *self, long long *a, int *v)
{
    CHBTrace t(&i089132b4);
    t.info(sA089132b4, *a);
    if ((unsigned long long)(*a - 0x120000) <= 0xffff) {
        switch (*a) {
        case 0x120001:
            t.info(sB089132b4);
            g089132b4(self, a, v, 0);
            break;
        case 0x120004:
            t.info(sC089132b4);
            g089132b4(self, a, v, 0);
            break;
        default: {
            t.warning(sD089132b4, *a);
            char *p = *(char **)(self + 52);
            char *vt = *(char **)p;
            int l0 = 3;
            int l1 = 2;
            (*(void (**)(char *, int *, long long *, int *))(vt + 64 + 40))(p, &l0, a, &l1);
        }
        }
    } else {
        t.warning(sE089132b4, *a);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l0 = 3;
        int l1 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 64 + 40))(p, &l0, a, &l1);
    }
}
