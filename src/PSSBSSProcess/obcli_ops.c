/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

int obcli_l2Connect(void *ch, void *addr, int a, int b, int c, unsigned char *opt, int d, int e, int f) __asm__("FUN_082264a4");
int bt_l2Disconnect(void *ch) __asm__("FUN_081f3dbc");
void obex_cliStart(void *o, unsigned char f) __asm__("FUN_081f86f8");
int obcli_abort(struct obcli *c) __asm__("FUN_08225c64");
int obcli_disconnect(struct obcli *c) __asm__("FUN_08225cfc");
void obcli_send(struct obcli *c, unsigned char f) __asm__("FUN_08225d88");

int obcli_abort(struct obcli *c)
{
    int ret = 1;

    if (c == 0)
        return 18;
    if (c->ucb == 0)
        return 18;
    if (dl_contains(&obcli_tab.list, &c->dl) == 0)
        return 13;
    if (c->f292 == 1 && (short)c->f290 >= 0) {
        ret = obcli_l2Connect(c->f120, c->fc, 7, 0, 0, 0, 0, 0, 0);
        if (ret == 2)
            c->f290 |= 0x8004;
    }
    return ret;
}

int obcli_disconnect(struct obcli *c)
{
    int ret;

    if (c == 0)
        return 18;
    if (c->ucb == 0)
        return 18;
    if (dl_contains(&obcli_tab.list, &c->dl) == 0)
        return 13;
    if (c->f292 == 1) {
        ret = obcli_l2Connect(c->f120, c->fc, 2, 0, 0, 0, 0, 0, 0);
        if (ret == 2)
            c->f292 = 3;
    } else
        ret = bt_l2Disconnect(c->fc);
    return ret;
}

void obcli_send(struct obcli *c, unsigned char f)
{
    c->f9c = c->f8;
    obex_cliStart(c->f94, f);
}
