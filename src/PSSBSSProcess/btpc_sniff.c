/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_sniff(struct btpc *p) __asm__("FUN_0820d7ec");

int btpc_sniff(struct btpc *p)
{
    int ret = 0;
    int r;
    struct btport_uev uev;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    if (p == 0)
        return 3;
    r = obex_linkSniff(&p->link);
    switch (r) {
    case 0:
        uev.code = 12;
        p->cb(&uev, p->ctx);
        break;
    case 2:
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
