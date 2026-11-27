/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkConnected(struct obex_link *l)
{
    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) == 0)
        return 0;
    if (l->acl == 0 || l->acl->dev == 0)
        return 0;
    return l->acl->dev->f72 != 0;
}
