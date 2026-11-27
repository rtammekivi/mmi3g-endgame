/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkAnyFlag8(void) __asm__("FUN_081e7110");

int obex_linkAnyFlag8(void)
{
    struct dl *p;

    for (p = obex_links.next; p != &obex_links; p = p->next)
        if (((struct obex_link *)p)->flags & 8)
            return 1;
    return 0;
}
