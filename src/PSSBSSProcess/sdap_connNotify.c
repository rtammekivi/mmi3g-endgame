/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

void sdap_connNotify(struct sdap_conn *c) __asm__("FUN_081debac");

void sdap_connNotify(struct sdap_conn *c)
{
    c->fn(&c->info, c->ctx);
}
