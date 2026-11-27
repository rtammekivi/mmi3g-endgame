/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "enumtab.h"

int DataBase_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080c1880");

int DataBase_enumToStr(int v, const char **out, const struct enumtab *t)
{
    int ret = 1;
    int i;

    if (out != 0) {
        if (t != 0) {
            *out = 0;
            i = 0;
            while (t[i].name != 0 && ret == 1) {
                if (v == t[i].val) {
                    *out = t[i].name;
                    ret = 0;
                } else
                    i++;
            }
        }
    }
    return ret;
}
