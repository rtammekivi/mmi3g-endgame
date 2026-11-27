/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

extern struct dl obex_pool __asm__("d_083d4e5c");

void obex_poolPut(void *p) __asm__("FUN_081e6194");

void obex_poolPut(void *p)
{
    dl_insertTail(&obex_pool, (struct dl *)((char *)p - 60));
}
