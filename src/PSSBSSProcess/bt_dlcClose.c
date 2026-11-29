/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
int bt_reqCancel(struct bt_chReq *r) __asm__("FUN_081f0bd8");
int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
struct dl *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_remove(struct dl *n) __asm__("FUN_081ea160");
void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");

void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");

struct gm { char pad[0xf0a8]; struct bt_mux mux[7]; };
struct gd { char pad[0xf0b0]; struct bt_dlc dlc[6][118]; };
extern struct gm gM __asm__("d_083d6d6c");
extern struct gd gD __asm__("d_083d6d6c");
#define CH(m, j) ((struct bt_ch *)gD.dlc[m][j].ch)

void bt_dlcClose(unsigned char m, unsigned char j)
{
    struct bt_ch *c = CH(m, j);
    int notify = 1;
    unsigned char f = gD.dlc[m][j].flags;
    int srv;
    struct bt_ch *x;

    if ((f & 2) || (f & 0x40))
        bt_timerStop(c->tmr, 1);
    if (CH(m, j)->st == 7) {
        notify = 0;
        bt_reqCancel(&c->req);
    } else if (CH(m, j)->st == 8)
        notify = 0;
    CH(m, j)->st = 0;
    gM.mux[m].f100--;
    gD.dlc[m][j].flags = 0;
    CH(m, j)->f54 = 0;
    x = CH(m, j);
    x->f7a = x->f7f;
    srv = x->f53 >> 1;
    if (srv - 1 <= 7 && dl_contains(&(bt_srvChans - 1)[srv].list, (struct dl *)x)) {
        CH(m, j)->mtu = CH(m, j)->f80;
        (bt_srvChans - 1)[srv].nconn--;
    }
    while ((struct dl *)CH(m, j)->txq[0] != (struct dl *)CH(m, j)->txq) {
        gM.mux[m].peer = (struct bt_muxPeer *)dl_pop((struct dl *)CH(m, j)->txq);
        bt_chEvent(CH(m, j), (void *)17, 6, 0);
    }
    dl_remove(&gD.dlc[m][j].dl);
    gD.dlc[m][j].ch = 0;
    if (notify)
        bt_chEvent(c, 0, 4, 0);
}
