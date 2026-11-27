/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"
#include "bttimer.h"

void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void bt_srvTimeout(struct bt_timer *t) __asm__("FUN_081f6e34");

int bt_srvFind(unsigned char m, unsigned char srv, struct bt_ch **pc) __asm__("FUN_081f6d70");

int bt_srvFind(unsigned char m, unsigned char srv, struct bt_ch **pc)
{
    struct dl *q;
    int ret = 1;

    if (srv != 0 && srv - 1 <= 7 && (bt_glob.srv[srv].flags & 1)) {
        for (q = (bt_srvChans - 1)[srv].list.next; q != &(bt_srvChans - 1)[srv].list; q = q->next) {
            struct bt_ch *c = (struct bt_ch *)q;

            if (c->f54 & 1)
                continue;
            *pc = c;
            if (c->f54 & 2) {
                if (c->f51 == m) {
                    ret = 0;
                    break;
                }
                continue;
            }
            c->f54 |= 2;
            (*pc)->f51 = m;
            (*pc)->tmr[0].cb = bt_srvTimeout;
            (*pc)->tmr[0].owner = (void *)(m << 8 | srv);
            bt_timerStart((*pc)->tmr, 60000, 1);
            ret = 0;
            break;
        }
    }
    return ret;
}
