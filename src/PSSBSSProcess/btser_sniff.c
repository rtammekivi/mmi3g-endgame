/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_sniff(struct btser *s) __asm__("FUN_0820bff8");

int btser_sniff(struct btser *s)
{
    int ret = 0;
    int r;
    struct btport_uev uev;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    if (s == 0)
        return 3;
    r = obex_linkSniff(&s->link);
    switch (r) {
    case 0:
        uev.code = 12;
        s->cb(&uev, s->ctx);
        break;
    case 2:
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
