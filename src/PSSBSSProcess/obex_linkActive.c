/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkActive(struct obex_link *l)
{
    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) == 0)
        return 0;
    return l->flags & 1;
}
