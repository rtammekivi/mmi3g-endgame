/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_scoDisconnect(struct bt_sco *s) __asm__("FUN_081f26dc");

int bt_scoDisconnect(struct bt_sco *s)
{
    int ret = 11;

    if (s == 0)
        return 18;
    if (dl_contains(&bt_glob.hq[1], &s->dl) || bt_glob.cur == s) {
        if ((unsigned char)(s->st - 4) <= 1) {
            ret = 19;
            goto out;
        }
    } else if (s->st == 1 || s->st == 6 || s->st == 2)
        goto out;
    if (s->st == 3) {
        if (s->busy)
            goto out;
        s->st = 4;
        s->busy = 30;
        ret = 2;
        dl_insertTail(&bt_glob.hq[1], &s->dl);
        bt_hciKick();
    } else
        ret = 0;
out:
    return ret;
}
