/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

extern struct dl obex_clients __asm__("d_083d5414");

int obex_valid(struct obex *o)
{
    return dl_contains(&obex_clients, (struct dl *)o);
}
