/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void dl_remove(struct dl *n) __asm__("FUN_081ea160");
void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");

int bt_srvUnlink(struct bt_ch *c, unsigned char *srv) __asm__("FUN_081f6fa8");

int bt_srvUnlink(struct bt_ch *c, unsigned char *srv)
{
    unsigned char s = *srv - 1;
    struct dl *h = &bt_srvChans[s].list;
    int ret = 1;

    if (dl_contains(h, (struct dl *)c)) {
        ret = 11;
        if (!(c->f54 & 1)) {
            dl_remove((struct dl *)c);
            if (c->f54 & 2)
                bt_timerStop(c->tmr, 1);
            if (h->next == h)
                bt_glob.srv[s + 1].flags = 0;
            ret = 0;
        }
    }
    return ret;
}
