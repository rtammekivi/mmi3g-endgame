/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

int obsrv_none(void)
{
    return -1;
}

int obsrv_get(struct obsrv *p, void *buf, unsigned short *len, int *more)
{
    struct obsrv_get *g = &p->get;
    int r;

    if (g->left <= *len) {
        *len = g->left;
        p->st = 1;
    }
    if (g->buf != 0)
        obsrv_memcpy(buf, g->buf + g->off, *len);
    g->left -= *len;
    g->off += *len;
    r = 0;
    if (g->more != 0 || g->left != 0)
        r = 1;
    *more = r;
    return 0x20;
}
