/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

extern struct dl obex_pool __asm__("d_083d4e5c");

void *obex_poolGet(void) __asm__("FUN_081e604c");

void *obex_poolGet(void)
{
    if (obex_pool.next == &obex_pool)
        return 0;
    return (char *)dl_removeHead(&obex_pool) + 60;
}
