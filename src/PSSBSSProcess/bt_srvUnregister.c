/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_srvUnlink(struct bt_ch *c, unsigned char *srv) __asm__("FUN_081f6fa8");

int bt_srvUnregister(unsigned char *srv) __asm__("FUN_081f7044");

int bt_srvUnregister(unsigned char *srv)
{
    int ret = 1;
    unsigned char s = *srv - 1;
    struct dl *q;

    if (bt_glob.srv[s + 1].nconn == 0) {
        if (bt_glob.srv[s + 1].owner == srv) {
            if (bt_glob.srv[s + 1].flags & 1) {
                while ((q = bt_srvChans[s].list.next) != &bt_srvChans[s].list)
                    bt_srvUnlink((struct bt_ch *)q, srv);
            }
            bt_glob.srv[s + 1].flags = 0;
            bt_glob.srv[s + 1].owner = 0;
            ret = 0;
        }
    } else
        ret = 11;
    return ret;
}
