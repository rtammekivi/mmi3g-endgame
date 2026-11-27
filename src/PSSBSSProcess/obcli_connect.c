/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int obcli_send(struct obcli *c, int f) __asm__("FUN_08225d88");
int obcli_l2Connect(void *ch, void *addr, int a, int b, int c, unsigned char *opt, int d, int e, int f) __asm__("FUN_082264a4");
int obcli_connect(void *addr, struct obcli *c) __asm__("FUN_08225b8c");

int obcli_connect(void *addr, struct obcli *c)
{
    int ret;
    unsigned char mtu[2];

    if (addr == 0)
        return 18;
    if (c == 0)
        return 18;
    if (c->ucb == 0)
        return 18;
    if (dl_contains(&obcli_tab.list, &c->dl) == 0)
        return 13;
    if (obcli_tab.f18 == 0) {
        c->f8 = addr;
        ret = obcli_send(c, 0);
        if (ret == 2)
            c->f290 |= 1;
        else
            ret = 1;
    } else if (c->f292 == 0) {
        be16_put(mtu, 300);
        c->f28a = 300;
        ret = obcli_l2Connect(c->f120, c->fc, 0, 0, 2, mtu, 0, 0, 0);
        if (ret == 2)
            c->f292 = ret;
        else
            ret = 1;
    }
    return ret;
}
