/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_l2Disconnect(void *ch) __asm__("FUN_081f3dbc");
int obcli_l2Connect(void *ch, void *addr, int a, int b, int c, unsigned char *opt, int d, int e, int f) __asm__("FUN_082264a4");
int obcli_l2Retry(void *ch, void *addr) __asm__("FUN_08226638");
void obcli_l2Close(struct obcli *c, unsigned char *ev) __asm__("FUN_08226244");
void obcli_l2Open(struct obcli *c, unsigned char *ev) __asm__("FUN_082262a0");

void obcli_l2Close(struct obcli *c, unsigned char *ev)
{
    switch (ev[0x120]) {
    case 3:
        bt_l2Disconnect(c->fc);
        return;
    case 0x14:
        if (c->f288 != 0) {
            obcli_l2Retry(c->f120, c->fc);
            return;
        }
        c->f12e = 0;
        return;
    }
    bt_l2Disconnect(c->fc);
}

void obcli_l2Open(struct obcli *c, unsigned char *ev)
{
    unsigned char mtu[2];
    unsigned short n;

    if (ev[0x120] == 0x15) {
        n = 0x12c;
        be16_put(mtu, n);
        c->f28a = n;
        obcli_l2Connect(c->f120, c->fc, 0, 0, 2, mtu, 0, 0, 0);
        c->f292 = 2;
    } else
        bt_l2Disconnect(c->fc);
}
