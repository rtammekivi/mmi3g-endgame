/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen)
{
    int ret = 0;

    if (alen == blen && StarRec_PAL_memcmp(a, b, alen) == 0)
        ret = 1;
    return ret;
}
