/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"
#include "obexlink.h"

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
int btp_svcStart(struct btp_dev *d, unsigned char w, unsigned char a) __asm__("FUN_082147ec");
void btp_svcDone(struct btp_dev *d) __asm__("FUN_08214c5c");
void btp_linkEvent(void *l, unsigned char ev, int err) __asm__("FUN_08215370");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

int a2dp_linkError = 0;

void btp_linkEvent(void *l, unsigned char ev, int err)
{
    struct btp_dev *d = (struct btp_dev *)((char *)l - 0x1f4);
    struct btp_conn *c = d->pending;
    struct dl *n;

    if (ev != 1)
        return;
    a2dp_dbg_conn("btplink", err, ((struct obex_link *)l)->f10, 0);
    if (err != 0)
        a2dp_linkError = err;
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
