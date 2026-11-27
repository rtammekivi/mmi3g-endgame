/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_l2Sniff(struct obex_acl *acl) __asm__("FUN_081f26dc");

int obex_linkSniff(struct obex_link *l) __asm__("FUN_081e7ee4");

int obex_linkSniff(struct obex_link *l)
{
    int ret = 17;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) != 0) {
        if (l->flags & 1)
            ret = obex_l2Sniff(l->f34);
    } else
        ret = 13;
    return ret;
}
