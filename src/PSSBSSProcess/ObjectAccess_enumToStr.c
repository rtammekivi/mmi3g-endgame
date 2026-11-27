/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

extern const struct enumtab oaResultTab[] __asm__("d_082e2300");
extern const struct enumtab oaStateTab[] __asm__("d_082e22e8");

int ObjectAccess_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080c0b8c");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");
int OAState_toStr(int v, const char **out) __asm__("FUN_080c0be0");

int ObjectAccess_enumToStr(int v, const char **out, const struct enumtab *t)
{
    int ret = 1;
    int i;

    if (out != 0) {
        if (t != 0) {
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

int OAResult_toStr(int v, const char **out)
{
    return ObjectAccess_enumToStr(v, out, oaResultTab);
}

int OAState_toStr(int v, const char **out)
{
    return ObjectAccess_enumToStr(v, out, oaStateTab);
}
