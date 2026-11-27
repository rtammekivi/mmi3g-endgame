/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

int obex_clientMode(void *p, unsigned char mode) __asm__("FUN_081f86f8");

int obex_clientSetMode(struct obex_creg *c, unsigned char mode) __asm__("FUN_081e6848");

int obex_clientSetMode(struct obex_creg *c, unsigned char mode)
{
    c->fd0 = c->fb4;
    return obex_clientMode(&c->fc8, mode);
}
