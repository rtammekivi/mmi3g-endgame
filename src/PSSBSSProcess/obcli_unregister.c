/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

int obcli_unregister(struct obcli *c) __asm__("FUN_08225b38");

int obcli_unregister(struct obcli *c)
{
    int ret = 0;

    if (c == 0)
        return 18;
    if (dl_contains(&obcli_tab.list, &c->dl) == 0)
        return 13;
    if (c->f292 == 0)
        dl_unlink(&c->dl);
    else
        ret = 11;
    return ret;
}
