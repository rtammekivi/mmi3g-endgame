/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
int btp_svcStart(struct btp_dev *d, unsigned char w, unsigned char a) __asm__("FUN_082147ec");
void btp_svcDone(struct btp_dev *d) __asm__("FUN_08214c5c");
void btp_linkEvent(void *l, unsigned char ev, int err) __asm__("FUN_08215370");

void btp_linkEvent(void *l, unsigned char ev, int err)
{
    struct btp_dev *d = (struct btp_dev *)((char *)l - 0x1f4);
    struct btp_conn *c = d->pending;
    struct dl *n;

    if (ev != 1)
        return;
    if (err == 0) {
        for (n = btpool_used.next; n != btpool_used.prev; n = n->next) {
            if (bt_os_memeq((unsigned char *)d->cfg->f20 + 60, 6,
                            (unsigned char *)((struct btp_dev *)n)->cfg->f20 + 60, 6) != 0)
                goto done;
        }
        if (btp_svcStart(d, c->role, 0) == 2)
            return;
    }
done:
    btp_svcDone(d);
}
