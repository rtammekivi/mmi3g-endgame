/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int VCardDyn_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_080a06ec");
int VCardDyn_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080a074c");

extern const struct enumtab xonXoffTab[] __asm__("d_082bc78c");
extern const struct enumtab phoneCtrlTab[] __asm__("d_082bc75c");

int XonXoff_toStr(int v, const char **out) __asm__("FUN_080a0ac4");
int PhoneCtrl_fromStr(const char *s, int *out) __asm__("FUN_080a0ae0");

int XonXoff_toStr(int v, const char **out)
{
    return VCardDyn_enumToStr(v, out, xonXoffTab);
}

int PhoneCtrl_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, phoneCtrlTab);
}
