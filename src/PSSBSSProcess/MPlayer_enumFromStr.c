/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int MPlayer_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_081fd0f8");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int MPlayer_enumFromStr(const char *s, int *out, const struct enumtab *t)
{
    int ret = 1;
    int i;

    if (s != 0) {
        if (out != 0) {
            if (t != 0) {
                i = 0;
                while (t[i].name != 0 && ret == 1) {
                    if (StarRec_PAL_strcmp(s, t[i].name) == 0) {
                        *out = t[i].val;
                        ret = 0;
                    } else
                        i++;
                }
            }
        }
    }
    return ret;
}
