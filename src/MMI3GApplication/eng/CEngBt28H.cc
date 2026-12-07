/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int tab08900590(int, const char *, int *, int *, int, int *) __asm__("FUN_0804b430");
void free08900590(int) __asm__("FUN_0804c674");
int cmp08900590(int, const char *) __asm__("FUN_0804bcd4");
void fin08900590(int) __asm__("FUN_0804b938");

extern const CHBTraceInfo i08900590 __asm__("d_09d03314");
extern const char m1_08900590[] __asm__("s_096baee0");
extern const char q_08900590[] __asm__("s_096baf20");
extern const char m2_08900590[] __asm__("s_096baf3c");
extern const char c_08900590[] __asm__("s_096baf98");
extern const char m3_08900590[] __asm__("s_096baf9c");

int f08900590(char *self) __asm__("FUN_08900590");
int f08900590(char *self)
{
    CHBTrace t(&i08900590);
    if (!*(int *)(self + 28) || !*(int *)(self + 24)) {
        t.error(m1_08900590);
        return 0;
    }
    int err;
    int *res;
    int n;
    int ok = 0;
    if (tab08900590(*(int *)(self + 24), q_08900590, (int *)&res, &n, 0, &err)) {
        t.error(m2_08900590, err);
        free08900590(err);
    }
    if (n <= 0 || cmp08900590(res[1], c_08900590) != 0)
        t.error(m3_08900590);
    else
        ok = 1;
    fin08900590((int)res);
    return ok;
}
