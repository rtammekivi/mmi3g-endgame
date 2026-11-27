/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

extern struct dl obex_servers __asm__("d_083d541c");

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");

int obex_serverValid(struct obex *o)
{
    return dl_contains(&obex_servers, (struct dl *)o);
}
