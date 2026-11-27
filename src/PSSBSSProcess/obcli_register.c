/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

extern const unsigned char obcli_uuid[0x12] __asm__("d_08390d60");

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void obcli_event(void *ev) __asm__("FUN_08225e38");
void obcli_timeout(void *c) __asm__("FUN_0822631c");
int obcli_register(struct obcli *c, void (*cb)(struct obcli *c, void *res)) __asm__("FUN_08225a4c");

int obcli_register(struct obcli *c, void (*cb)(struct obcli *c, void *res))
{
    if (c == 0)
        return 18;
    if (cb == 0)
        return 18;
    if (dl_contains(&obcli_tab.list, &c->dl) != 0)
        return 5;
    bt_memset(c, 0, sizeof *c);
    c->fbe = 4;
    c->fc2 = 0;
    bt_memcpy(c->uuid, obcli_uuid, sizeof c->uuid);
    c->alen = 0x12;
    c->nattr = 6;
    c->ucb = cb;
    c->f292 = 0;
    c->attrs = c->uuid;
    c->f3b2 = 0;
    c->cb = obcli_event;
    c->f3c6 = 0;
    c->f3bc = 4;
    c->f3bd = 0;
    bt_memset(c->f120, 0, 0x16c);
    dl_insertTail(&obcli_tab.list, &c->dl);
    c->timeout = obcli_timeout;
    c->tmo = 0x29b;
    c->f1a = 0;
    return 0;
}
