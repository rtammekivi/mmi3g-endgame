/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "dlist.h"

int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");

int bt_srvRegister(struct dl *c, unsigned char *srv) __asm__("FUN_081f6eb4");

int bt_srvRegister(struct dl *c, unsigned char *srv)
{
    int ret = 1;
    unsigned int s = 0xfe;
    int i;

    if (*srv == 0) {
        for (i = 8; i != 0; i--) {
            if (!(bt_glob.srv[i].flags & 1)) {
                s = i - 1;
                *srv = i;
                ret = 0;
            } else if (dl_contains(&bt_srvChans[i - 1].list, c)) {
                ret = 5;
                break;
            }
        }
    } else if (*srv <= 8) {
        s = *srv - 1;
        if (bt_glob.srv[s + 1].owner == srv)
            ret = 0;
    }
    if (ret == 0) {
        if (!dl_contains(&bt_srvChans[s].list, c)) {
            dl_append(&bt_srvChans[s].list, c);
            bt_glob.srv[s + 1].flags |= 1;
            bt_glob.srv[s + 1].owner = srv;
        } else
            ret = 1;
    }
    return ret;
}
