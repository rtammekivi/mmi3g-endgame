/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo ti86036d4 __asm__("d_09ce2f2c");
extern const char sa86036d4[] __asm__("s_095a1344");
extern const char sb86036d4[] __asm__("s_095a1354");
extern const char sc86036d4[] __asm__("s_095a135c");
extern const char sd86036d4[] __asm__("s_095a136c");
extern const char se86036d4[] __asm__("s_095a137c");
extern const char sf86036d4[] __asm__("s_095a1394");
extern const char sg86036d4[] __asm__("s_095a13a8");
extern const char sh86036d4[] __asm__("s_095a13b8");
extern const char si86036d4[] __asm__("s_095a13cc");
extern const char sj86036d4[] __asm__("s_095a13dc");
extern const char sk86036d4[] __asm__("s_095a12b8");
extern const char sl86036d4[] __asm__("s_095a12fc");

int a86036d4(char *self, const char *s) __asm__("FUN_089eb664");
int b86036d4(int h, const char *a, const char *b) __asm__("FUN_0804ac34");
int c86036d4(int h, const char *a, int z) __asm__("FUN_08049964");
int d86036d4(int *p, const char *a) __asm__("FUN_0804c08c");
int e86036d4(int v, const char *a) __asm__("FUN_08049034");
int f86036d4(int h, int v) __asm__("FUN_08049b78");
int g86036d4(int h, const char *a, const char *b) __asm__("FUN_08048c60");
int h86036d4(char *self, int h, int z) __asm__("FUN_089eb9f4");
int i86036d4(int h) __asm__("FUN_0804ad68");

int f086036d4(char *self) __asm__("FUN_086036d4");
int f086036d4(char *self)
{
    int h = 0;
    int local = h;
    CHBString s(*(CHBString *)(self + 0x90));
    CHBTrace trace(&ti86036d4);
    h = a86036d4(self, sa86036d4);
    if (!h || b86036d4(h, sb86036d4, sc86036d4) || b86036d4(h, sd86036d4, se86036d4) ||
        c86036d4(h, sf86036d4, 0) || d86036d4(&local, sg86036d4) || e86036d4(local, sh86036d4) ||
        f86036d4(h, local) || g86036d4(h, si86036d4, s.c_str())) {
        trace.error(sj86036d4);
    } else {
        if (!h86036d4(self, h, 0))
            trace.error(sk86036d4);
        if (i86036d4(h))
            trace.error(sl86036d4);
    }
    return 1;
}
