/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int btp_subState(struct btp_sub *s) __asm__("FUN_0821ca70");
int btp_subClose(struct btp_sub *s) __asm__("FUN_0821c2cc");
int btp_sdpRemove(unsigned char w) __asm__("FUN_082147a4");
int btp_devClose(void *sub) __asm__("FUN_0821bfd8");

int btp_close(struct btp_conn *c) __asm__("FUN_08213e6c");

int btp_close(struct btp_conn *c)
{
    register int ret asm ("r9");
    unsigned char *n;
    unsigned char role;

    if (c == 0)
        return 18;
    ret = 13;
    if (dl_contains(&btpool_bufs.used, &c->link) == 0)
        ;
    else if (ret = 5, btp_subState(&c->sub) != 0)
        ;
    else if ((ret = btp_subClose(&c->sub)) == 0) {
        role = c->role;
        if (role == 0)
            n = &btpool_n0;
        else
            n = &btpool_n1;
        if (*n == 1)
            btp_sdpRemove(role);
        (*n)--;
        dl_unlink(&c->link);
        if (btpool_bufs.used.next == &btpool_bufs.used) {
            ret = btp_devClose(btpool.cur->sub);
            if (ret == 0) {
                dl_insertTail(&btpool.free, &btpool.cur->link);
                btpool.cur = (struct btp_dev *)ret;
            }
        }
    }
    return ret;
}
