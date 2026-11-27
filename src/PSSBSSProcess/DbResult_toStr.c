/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

extern const struct enumtab dbResultTab[] __asm__("d_082e3938");

int DataBase_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080c1880");
int DbResult_toStr(int v, const char **out) __asm__("FUN_080c18bc");

int DbResult_toStr(int v, const char **out)
{
    return DataBase_enumToStr(v, out, dbResultTab);
}
