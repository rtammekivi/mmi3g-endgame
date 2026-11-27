/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");

int obex_linkSetF5d(struct obex_link *l, unsigned char v)
{
    int ret = 13;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) != 0) {
        ret = 0;
        l->f5d = v;
    }
    return ret;
}
