/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

void *internStarRec_PAL_realloc(void *p, unsigned int size);
void *StarRec_PAL_memset(void *d, int c, unsigned int n);

int GdmDb_Reserve(void **items, int *n, int index, unsigned int size)
{
    unsigned int old;
    unsigned int len;
    int need;
    char *p;

    if (items == 0 || n == 0 || index < 0)
        return 0;
    old = (*n / 32 * 32 + 32) * size;
    need = index + 1;
    len = (need / 32 * 32 + 32) * size;
    if (*items == 0)
        old = 0;
    if (need > *n)
        *n = need;
    if (len <= old)
        return 1;
    p = internStarRec_PAL_realloc(*items, len);
    if (p == 0)
        return 0;
    StarRec_PAL_memset(p + old, 0, len - old);
    *items = p;
    return 1;
}
