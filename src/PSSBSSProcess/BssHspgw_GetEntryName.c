/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

int BssHspgw_GetEntryName(struct BssHspgwInst *inst, struct BssHspgwEntry *entry, char **out) __asm__("FUN_081b7ce0");

int BssHspgw_GetEntryName(struct BssHspgwInst *inst, struct BssHspgwEntry *entry, char **out)
{
    int ret = 0;
    char *s;
    unsigned int len;
    char *p;

    if (entry->name == 0)
        ret = 1;
    else if ((s = *entry->name) == 0)
        ret = 1;
    else if (out != 0) {
        len = StarRec_PAL_strlen(s);
        p = internStarRec_PAL_calloc(len + 1, 1);
        *out = p;
        if (p == 0)
            ret = 1;
        else
            StarRec_PAL_strncpy(p, s, len);
    }
    return ret;
}
