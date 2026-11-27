/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

void btpc_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_0820d850");

#define BTPC(l) ((struct btpc *)((char *)(l) - 16))

void btpc_linkEvent(struct obex_link *l, unsigned char ev, int arg)
{
    struct btport_uev uev;

    switch (ev) {
    case 5:
        if (arg != 0)
            uev.code = 11;
        else
            uev.code = 10;
        break;
    case 6:
        uev.code = 12;
        break;
    default:
        return;
    }
    BTPC(l)->cb(&uev, BTPC(l)->ctx);
}
