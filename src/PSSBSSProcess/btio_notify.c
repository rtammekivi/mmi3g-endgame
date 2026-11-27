/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_notify(int code, const void *addr, int arg) __asm__("FUN_0820ddec");

void btio_notify(int code, const void *addr, int arg)
{
    char buf[28];
    struct btio_ev ev;
    struct btio_slot *s;
    int i;

    if (arg == 0)
        return;
    bt_addr2str(addr, buf);
    ev.addr = buf;
    ev.code = 0;
    ev.arg = arg;
    switch (code) {
    case 0:
        ev.code = 35;
        break;
    case 1:
        ev.code = 36;
        break;
    case 5:
        ev.code = 34;
        break;
    }
    s = btio_slots;
    for (i = 0; i < 3; i++, s++)
        if (s->used)
            s->cb(&ev, s->ctx);
}
