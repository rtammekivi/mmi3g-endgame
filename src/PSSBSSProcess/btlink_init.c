/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

extern int btlink_sink __asm__("d_083b668c");

int bt_register(void *sink) __asm__("FUN_081e81ac");

int btlink_init(int arg) __asm__("FUN_081d53c8");

int btlink_init(int arg)
{
    struct btlink_entry *e;
    struct btlink_chan *c;
    struct btlink_listener *l;
    int open = 0;
    int i;

    if (arg == 0)
        return 3;
    btlink_arg = arg;
    c = btlink_chans;
    c->state = open == 1;
    c++;
    c->state = open == 1;
    l = btlink_listeners;
    l->used = open == 1;
    l++;
    l->used = open == 1;
    for (i = 0, e = btlink_entries; i < 2; i++, e++)
        if (e->used) {
            bt_respond(e->f10, 0);
            e->used = 0;
        }
    if (bt_register(&btlink_sink) == 0)
        return 0;
    return 5;
}
