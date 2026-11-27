/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int DmlMgr_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_0804b950");

extern const struct enumtab resultTab[] __asm__("d_08240954");

int Result_fromStr(const char *s, int *out) __asm__("FUN_0804b9b0");

int Result_fromStr(const char *s, int *out)
{
    return DmlMgr_enumFromStr(s, out, resultTab);
}
