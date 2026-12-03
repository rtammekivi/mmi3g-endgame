/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_attr {
    unsigned short id;
    unsigned short len;
    unsigned char *val;
    int f8;
};

void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
void btio_devDefaults(struct btio_dev *d) __asm__("FUN_08226a48");
void btio_devFlush(struct btio_dev *d) __asm__("FUN_08226a20");
int btio_srvRelease(struct btio_dev *d) __asm__("FUN_08226b9c");
void btio_chEvent(void) __asm__("FUN_08226f2c");
void btio_sdpEvent(unsigned char *ev) __asm__("FUN_08226a9c");
int bt_chOpen(struct bt_ch *c, void *arg, unsigned char n) __asm__("FUN_081f389c");
int sppch_sdpAdd(void *r) __asm__("FUN_081fa20c");
unsigned char btp_svcSearch(struct btio_sdp *s, unsigned char a) __asm__("FUN_081f86f8");

static __inline__ int btio_sdpAddChn(struct btio_dev *d, struct btio_sdpRec *rec, unsigned char chn)
{
    struct btio_attr *a = (struct btio_attr *)rec->attrs;
    short i;

    for (i = 0; i < rec->nattr; i++)
        if (a[i].id == 4) {
            a[i].val[a[i].len - 1] = chn;
            break;
        }
    return sppch_sdpAdd(d->u.srv->rec);
}

static __inline__ int btio_listen(struct btio_dev *d)
{
    int ret;
    struct btio_srv *s;

    btio_devDefaults(d);
    d->excl = 0;
    d->ch.f8 = btio_chEvent;
    d->up = 0;
    d->ch.mtu = 0x29b;
    d->ch.f0e = 63;
    d->f7 = 0;
    btio_unlock(d->f0);
    ret = bt_chOpen(&d->ch, d->u.srv, d->f9e);
    d->up = 1;
    btio_lock(d->f0);
    if (ret == 0) {
        s = d->u.srv;
        if (s->refs == 0) {
            ret = btio_sdpAddChn(d, s->rec, s->used);
            if (ret != 0) {
                btio_srvRelease(d);
                ret = 1;
                btio_devFlush(d);
                d->up = 0;
                d->u.srv->refs--;
            }
        }
        d->u.srv->refs++;
    }
    return ret;
}

static __inline__ int btio_connect(struct btio_dev *d, int link)
{
    btio_devDefaults(d);
    d->ch.f8 = btio_chEvent;
    d->ch.mtu = 0x29b;
    d->ch.f0e = 63;
    d->lnk.link = link;
    d->sdp.f2a = 4;
    d->sdp.f2c = 3;
    d->sdp.link = link;
    d->sdp.f2e = 0;
    d->sdp.cb = btio_sdpEvent;
    if (btp_svcSearch(&d->sdp, 0) == 2)
        return 0;
    return 1;
}

int btio_devWrite(struct btio_dev *d, void *buf)
{
    int ret;

    if (d == 0)
        return 1;
    btio_lock(d->f0);
    {
        register int srv __asm__("r0") = d->flags & 1;

        if (srv) {
            if (d->excl != 0)
                return 1;
            ret = btio_listen(d);
        } else {
            if (d->excl != 1)
                return 1;
            ret = btio_connect(d, (int)buf);
        }
    }
    btio_unlock(d->f0);
    return ret;
}
