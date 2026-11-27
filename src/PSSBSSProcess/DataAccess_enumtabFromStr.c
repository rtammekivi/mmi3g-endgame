/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int DataAccess_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08062750");

int DataAccess_enumFromStr(const char *s, int *out, const struct enumtab *t)
{
    int ret = 1;

    if (s == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (t == 0)
        ret = 1;
    else {
        const struct enumtab *p = t;

        goto test;
        do {
            if (StarRec_PAL_strcmp(s, p->name) == 0) {
                ret = 0;
                *out = p->val;
            } else
                p++;
test:;
        } while (p->name != 0 && ret == 1);
    }
    return ret;
}
